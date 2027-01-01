#include "f4_common.h"
#include <string.h>
#include "TESForm.h"
#include "NiObject.h"
#include <intrin.h>
#include <new>
#include "BSTArray.h"
#include <stdint.h>
#include <float.h>
#include "MemoryManager.h"
#include <emmintrin.h>
#include <type_traits>

// @f4 0x1410f1740
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::<lambda_3763db3ea44bebb6b5a5ba80abe5d030>   bsmodeldb.h:365
namespace f4m_1410f1750 {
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
}   // namespace f4m_1410f1750

// @f4 0x1410f1760
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::operator()   bsmodeldb.h:365
namespace f4m_1410f1770 {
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
}   // namespace f4m_1410f1770

// @f4 0x1410f17a0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::<lambda_3917b636d00e7b1a4c4f23c1c804481b>   bsqueuedresourcecollection.h:216
namespace f4m_1410f17b0 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* lambda_3917b636_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_1410f17b0

// @f4 0x1410f17b0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1410f17c0 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1458cd0a0;

void BSResource_Streamer_RescheduleEntry(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool lambda_3917b636_op_call(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry((char*)DAT_1458cd0a0 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_1410f17c0

// @f4 0x1410f1800
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1410f1810 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry1410f1810 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager1410f1810 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager1410f1810* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry(void* list, Entry1410f1810* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_4b841932_op_call(void* context, Entry1410f1810** item)
{
    EntryManager1410f1810* manager = DAT_1458cd0a0;
    Entry1410f1810* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_1410f1810

// @f4 0x1410f1ad0
// CombatBehaviorContextBlock::CheckShouldParry   combatbehaviorblock.cpp:113
namespace f4m_1410f1ae0 {
class CombatBehaviorContextBlock
{
public:
    bool CombatBehaviorContextBlock_CheckShouldParry() const;

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48;
    TESForm* blockingItem;      // 0x50
};

// Selector of the "Block/Parry Selector" node: no item, or an item of the form type 0x2b.
bool CombatBehaviorContextBlock::CombatBehaviorContextBlock_CheckShouldParry() const
{
    return !blockingItem || blockingItem->cFormType == 0x2b;
}
}   // namespace f4m_1410f1ae0

// @f4 0x1410f20f0
// CombatBehaviorBlockAttack::SaveGame   combatbehaviorblock.cpp:199
namespace f4m_1410f2100 {
void AITimer_SaveGame(NiObject* object, void* arg);

void CombatBehaviorBlockAttack_SaveGame(NiObject* object, void* arg)
{
    AITimer_SaveGame(object, arg);
    AITimer_SaveGame(reinterpret_cast<NiObject*>(reinterpret_cast<uintptr_t>(object) + 8), arg);
}
}   // namespace f4m_1410f2100

// @f4 0x1410f2130
// CombatBehaviorBlockAttack::LoadGame   combatbehaviorblock.cpp:209
namespace f4m_1410f2140 {
void AITimer_LoadGame(NiObject* object, void* arg);

void CombatBehaviorBlockAttack_LoadGame(NiObject* object, void* arg)
{
    AITimer_LoadGame(object, arg);
    AITimer_LoadGame(reinterpret_cast<NiObject*>(reinterpret_cast<uintptr_t>(object) + 8), arg);
}
}   // namespace f4m_1410f2140

// @f4 0x1410f2500
// CombatBehaviorBlockThreat::SaveGame   combatbehaviorblock.cpp:276
namespace f4m_1410f2510 {
void AITimer_SaveGame(NiObject* object, void* arg);

void CombatBehaviorBlockThreat_SaveGame(NiObject* object, void* arg)
{
    AITimer_SaveGame(object, arg);
    AITimer_SaveGame(reinterpret_cast<NiObject*>(reinterpret_cast<uintptr_t>(object) + 8), arg);
}
}   // namespace f4m_1410f2510

// @f4 0x1410f2540
// CombatBehaviorBlockThreat::LoadGame   combatbehaviorblock.cpp:286
namespace f4m_1410f2550 {
void AITimer_LoadGame(NiObject* object, void* arg);

void CombatBehaviorBlockThreat_LoadGame(NiObject* object, void* arg)
{
    AITimer_LoadGame(object, arg);
    AITimer_LoadGame(reinterpret_cast<NiObject*>(reinterpret_cast<uintptr_t>(object) + 8), arg);
}
}   // namespace f4m_1410f2550

// @f4 0x1410f2bb0
// CombatBehaviorBlock::SaveGame   combatbehaviorblock.cpp:395
namespace f4m_1410f2bc0 {
extern "C" void AITimer_SaveGame(void* self, void* arg);

extern "C" void CombatBehaviorBlock_SaveGame(void* self, void* arg)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    AITimer_SaveGame(p, arg);
    AITimer_SaveGame(p + 8, arg);
    AITimer_SaveGame(p + 0x10, arg);
}
}   // namespace f4m_1410f2bc0

// @f4 0x1410f2bf0
// CombatBehaviorBlock::LoadGame   combatbehaviorblock.cpp:406
namespace f4m_1410f2c00 {
extern "C" void AITimer_LoadGame(void* self, void* arg);

extern "C" void CombatBehaviorBlock_LoadGame(void* self, void* arg)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    AITimer_LoadGame(p, arg);
    AITimer_LoadGame(p + 8, arg);
    AITimer_LoadGame(p + 0x10, arg);
}
}   // namespace f4m_1410f2c00

// @f4 0x1410f2e40
// CombatBehaviorBash::Update   combatbehaviorblock.cpp:450
namespace f4m_1410f2e50 {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

class Actor;
class CombatBehaviorTreeNode;
class HandleManager;
template <int A, int B> class BSUntypedPointerHandle;
template <class T> class NiPointer;

class BGSEquipIndex
{
public:
    uint32_t uiIndex;
};

template <class T, class H>
class BSPointerHandle
{
public:
    BSPointerHandle(const BSPointerHandle& arHandle) : iBits(arHandle.iBits) {}
    uint32_t iBits;
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

class BSHandleRefObject
{
public:
    virtual void Slot0();
    virtual void DeleteThis() throw();

    void DecRefHandle() throw()
    {
        if ((AtomicDecrement(&iRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    volatile long iRefCount;
};

class Actor
{
public:
    uint32_t GetAttackState() const { return (uiActorStateFlags >> 25) & 7; }

    char pad00[0x20];
    BSHandleRefObject handleRef;    // 0x20
    char pad30[0x130 - 0x30];
    uint32_t uiActorStateFlags;     // 0x130 (ActorState)
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    T* m_pObject;
};

template <class T, class M>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arSmartPointerOut);
};

extern const ActorHandle BSUntypedPointerHandle_hNull;    // the null handle

// Actor source as held by the combat controller: the cached actor wins over the handle.
struct CombatActorSource_1410f2e50
{
    Actor* pCached;
    ActorHandle hActor;

    CombatActorSource_1410f2e50(Actor* apCached, ActorHandle ahActor)
        : pCached(apCached), hActor(apCached ? BSUntypedPointerHandle_hNull : ahActor) {}
};

struct CombatActorResolver_1410f2e50
{
    NiPointer<Actor> spActor;
    Actor* pActor;

    void Resolve(const CombatActorSource_1410f2e50& arSource)
    {
        if (arSource.hActor.iBits)
        {
            BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(arSource.hActor, spActor);
            pActor = spActor.m_pObject;
        }
        else
        {
            pActor = arSource.pCached;
        }
    }
};

class CombatController
{
public:
    char pad000[0x68];
    ActorHandle hAttacker;      // 0x68
    char pad06c[0x178 - 0x6c];
    Actor* pCachedAttacker;     // 0x178
};

template <class A, class B>
struct BSTTuple
{
    A first;
    B second;
};

class CombatBehaviorStack
{
public:
    unsigned char* pBuffer;     // 0x00
    uint32_t uiBufferSize;      // 0x08
    uint32_t uiSize;            // 0x0c
};

// BSTSmallArray<BSTTuple<const CombatBehaviorTreeNode*, unsigned int>, 16>
struct StackFrameArray_1410f2e50
{
    typedef BSTTuple<const CombatBehaviorTreeNode*, unsigned int> Frame;

    Frame* GetData() const { return (uiCapacity & 0x80000000) ? (Frame*)&pHeap : pHeap; }

    uint32_t uiCapacity;        // 0x00 (flag 0x80000000: local storage)
    uint32_t pad04;
    Frame* pHeap;               // 0x08 (or the first local element)
};

struct CombatBlackboard_1410f2e50
{
    char pad00[0x68];
    CombatController* pCombatController;    // 0x68
};

class CombatBehaviorThread
{
public:
    class ObjectPtr
    {
    public:
        template <class T>
        T* Get() const
        {
            return (T*)(pThread->Stack.pBuffer + pThread->StackFrameArray.GetData()[uiFrame].second);
        }

        CombatBehaviorThread* pThread;  // 0x00
        uint32_t uiFrame;               // 0x08
    };

    void SetFailed(bool abFailed);
    void Ascend();

    CombatBehaviorStack Stack;                      // 0x000
    StackFrameArray_1410f2e50 StackFrameArray;      // 0x010
    char pad020[0x128 - 0x20];
    ObjectPtr ContextPtr;                           // 0x128
    char pad138[0x158 - 0x138];
    CombatBlackboard_1410f2e50* pBlackboard;        // 0x158
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

class CombatBehaviorBash
{
public:
    void Update();
};

// src: PC_PDB_2019 0x1410f2e50
void CombatBehaviorBash::Update()
{
    CombatController* controller = CombatBehaviorController_pCurrentThread->pBlackboard->pCombatController;
    CombatActorSource_1410f2e50 source(controller->pCachedAttacker, controller->hAttacker);
    CombatActorResolver_1410f2e50 spattacker;
    spattacker.Resolve(source);
    Actor* held = spattacker.spActor.m_pObject;
    Actor* attacker = spattacker.pActor;
    if (attacker->GetAttackState() == 0)
        CombatBehaviorController_pCurrentThread->Ascend();
    if (held)
        held->handleRef.DecRefHandle();
}
}   // namespace f4m_1410f2e50

// @f4 0x1410f31e0
// CombatBehaviorTreeBlock::Initialize   combatbehaviorblock.cpp:43
namespace f4m_1410f31f0 {

struct BehaviorTree;
struct MemoryManager;
struct FixedString { const char* text; };
struct TreeNode {
    const void* dispatch;
    FixedString name;
    TreeNode* parent;
    TreeNode** children;
    uint32_t count, capacity;
};
struct TreeBranch : BSTArrayHeapAllocator, BSTArrayBase {
    void Release();
};
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator*);
void BSTArrayBase_dtor(BSTArrayBase*);
inline void TreeBranch::Release() {
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager*, int32_t*);
void* MemoryManager_Allocate(MemoryManager*, size_t, uint32_t, bool);
TreeNode* CombatBehaviorTreeNode_ctor(TreeNode*);
TreeBranch* CombatBehaviorTree_AddNode(TreeBranch*, const char*, TreeNode*);
TreeBranch* CombatBehaviorTree_TreeBuilder_op_convert(TreeBranch*, TreeBranch*);
TreeBranch* CombatBehaviorTree_TreeBuilder_op_at(TreeBranch*, TreeBranch*);
TreeNode* CombatBehaviorTree_TreeBuilder_GetNode(TreeBranch*);
void CombatBehaviorTreeNode_AddChild(TreeNode*, TreeNode*);
void CombatBehaviorTree_CreateTree(BehaviorTree*, TreeNode*);
FixedString* BSFixedString_ctor(FixedString*, const char*);
FixedString* BSFixedString_op_assign(FixedString*, FixedString*);
void BSFixedString_dtor(FixedString*);
int FormatTextBuffer(char*, size_t, const char*, ...);

template<class T>
inline T* AllocateNode() {
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return static_cast<T*>(MemoryManager_Allocate(&DAT_1438cc980, sizeof(T), 0, false));
}


extern const char DAT_142d0b948;
extern const char DAT_142d697f8;
extern const char DAT_142d0de88;
extern const char DAT_142d0acd8;
extern const char DAT_142d0ac18;
extern const char DAT_142d69738;
extern const char DAT_142d695b8;
extern const char DAT_142d698b8;
extern const char DAT_142d69678;
extern const char DAT_142d694f8;
extern const char DAT_142d0d708;
extern const char DAT_142d69858;
extern const char DAT_142d69438;

class Actor;
struct EquipContext;
struct InventoryItem;
struct BlockContext;
struct Attacker {};
struct ChanceExpression { float (*evaluate)(Actor*); Attacker subject; };
struct RandomExpression { bool (*test)(float); ChanceExpression chance; };
struct Target {};
struct ActorPair { Attacker attacker; Target target; };
struct PairChanceExpression { float (*evaluate)(Actor*, Actor*); ActorPair subjects; };
struct PairRandomExpression { bool (*test)(float); PairChanceExpression chance; };
struct PairRandomNode : TreeNode { PairRandomExpression expression; bool enabled; };
struct RandomNode : TreeNode { RandomExpression expression; bool enabled; };
struct IdleNode : TreeNode { float duration; };
struct ValueNode : TreeNode { TreeNode* child; bool (*select)(BlockContext*); };
struct ContextNode : TreeNode { const InventoryItem* (*item)(EquipContext*); unsigned attackType; };
bool RandomBoolChance(float);
const InventoryItem* CombatBehaviorEquipContext_QEquippedItem(EquipContext*);
bool CombatBehaviorContextBlock_CheckShouldParry_2(BlockContext*);
float CombatAIFormulas_CalcParryChance(Actor*);
float CombatAIFormulas_CalcBlockThreatChance(Actor*);
float CombatAIFormulas_CalcBashChance(Actor*,Actor*);
float CombatAIFormulas_CalcBlockChance(Actor*);
float CombatAIFormulas_CalcOffensiveBashChance(Actor*,Actor*);
float CombatAIFormulas_CalcBlockAttackChance(Actor*);

class CombatBehaviorTree {
public:
    class CombatBehaviorAttacker {};
};
template<class F, class A> class CombatBehaviorFunc1 {
public:
    F evaluate;
    A argument;
};
template<class F> class CombatBehaviorExpression {
public:
    F function;
};
typedef CombatBehaviorExpression<CombatBehaviorFunc1<float (*)(Actor*), CombatBehaviorTree::CombatBehaviorAttacker>> Chance;
typedef CombatBehaviorExpression<CombatBehaviorFunc1<bool (*)(float), Chance>> Predicate;
class BehaviorNode {
public:
    virtual ~BehaviorNode();
    FixedString name;
    TreeNode* parent;
    TreeNode** children;
    uint32_t count, capacity;
};
template<class E> class CombatBehaviorTreeConditionalNode : public BehaviorNode {
public:
    CombatBehaviorTreeConditionalNode(const E& value) : expression(value), enabled(true) {}
    E expression;
    bool enabled;
};
typedef CombatBehaviorTreeConditionalNode<Predicate> ParryCondition;

inline ParryCondition* MakeParryCondition(const Predicate& predicate) {
    ParryCondition* node;
    if (ParryCondition* storage = AllocateNode<ParryCondition>()) {
        CombatBehaviorTreeNode_ctor(reinterpret_cast<TreeNode*>(storage));
        node = new (storage) ParryCondition(predicate);
    } else {
        node = nullptr;
    }
    return node;
}
// src: branch names identify the parry and block behavior tree.
void BuildBlockBehaviorTree(BehaviorTree* tree) {
    IdleNode* parryIdle;
    if (IdleNode* storage=AllocateNode<IdleNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch=&DAT_142d0b948;
        storage->duration=0.1f;
        parryIdle=storage;
    } else {
        parryIdle=0;
    }
    TreeNode* parry;
    if (TreeNode* storage=AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch=&DAT_142d697f8;
        parry=storage;
    } else {
        parry=0;
    }
    Chance randomParryChance;
    randomParryChance.function.evaluate = CombatAIFormulas_CalcParryChance;
    Predicate randomParryPredicate;
    randomParryPredicate.function.argument = randomParryChance;
    randomParryPredicate.function.evaluate = RandomBoolChance;
    ParryCondition* randomParry = MakeParryCondition(randomParryPredicate);
    char randomParryLabel[260];
    FormatTextBuffer(randomParryLabel,sizeof(randomParryLabel),"RandomNode - %s","Parry");
    FixedString randomParryName;
    BSFixedString_op_assign(&randomParry->name,BSFixedString_ctor(&randomParryName,randomParryLabel));
    BSFixedString_dtor(&randomParryName);
    CombatBehaviorTreeNode_AddChild(reinterpret_cast<TreeNode*>(randomParry), parry);
    TreeBranch parryBranch;
    CombatBehaviorTree_AddNode(&parryBranch,"Parry",parry);
    TreeNode* parrySelector;
    if (TreeNode* storage=AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch=&DAT_142d0acd8;
        parrySelector=storage;
    } else {
        parrySelector=0;
    }
    TreeNode* parryRepeat;
    if (TreeNode* storage=AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch=&DAT_142d0ac18;
        parryRepeat=storage;
    } else {
        parryRepeat=0;
    }
    IdleNode* blockIdle;
    if (IdleNode* storage=AllocateNode<IdleNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch=&DAT_142d0b948;
        storage->duration=0.25f;
        blockIdle=storage;
    } else {
        blockIdle=0;
    }
    TreeNode* threat;
    if (TreeNode* storage=AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch=&DAT_142d69738;
        threat=storage;
    } else {
        threat=0;
    }
    ChanceExpression randomThreatChance;
    randomThreatChance.evaluate=CombatAIFormulas_CalcBlockThreatChance;
    RandomExpression randomThreatPredicate={RandomBoolChance,randomThreatChance};
    RandomNode* randomThreat;
    if (RandomNode* storage=AllocateNode<RandomNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch=&DAT_142d0de88;
        storage->expression=randomThreatPredicate;
        storage->enabled=true;
        randomThreat=storage;
    } else {
        randomThreat=0;
    }
    char randomThreatLabel[260];
    FormatTextBuffer(randomThreatLabel,sizeof(randomThreatLabel),"RandomNode - %s","Block Threat");
    FixedString randomThreatName;
    BSFixedString_op_assign(&randomThreat->name,BSFixedString_ctor(&randomThreatName,randomThreatLabel));
    BSFixedString_dtor(&randomThreatName);
    CombatBehaviorTreeNode_AddChild(randomThreat,threat);
    TreeBranch threatBranch;
    CombatBehaviorTree_AddNode(&threatBranch,"Block Threat",threat);
    TreeNode* bash;
    if (TreeNode* storage=AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch=&DAT_142d695b8;
        bash=storage;
    } else {
        bash=0;
    }
    PairChanceExpression randomBashChance;
    randomBashChance.evaluate=CombatAIFormulas_CalcBashChance;
    PairRandomExpression randomBashPredicate={RandomBoolChance,randomBashChance};
    PairRandomNode* randomBash;
    if (PairRandomNode* storage=AllocateNode<PairRandomNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch=&DAT_142d698b8;
        storage->expression=randomBashPredicate;
        storage->enabled=true;
        randomBash=storage;
    } else {
        randomBash=0;
    }
    char randomBashLabel[260];
    FormatTextBuffer(randomBashLabel,sizeof(randomBashLabel),"RandomNode - %s","Bash");
    FixedString randomBashName;
    BSFixedString_op_assign(&randomBash->name,BSFixedString_ctor(&randomBashName,randomBashLabel));
    BSFixedString_dtor(&randomBashName);
    CombatBehaviorTreeNode_AddChild(randomBash,bash);
    TreeBranch bashBranch;
    CombatBehaviorTree_AddNode(&bashBranch,"Bash",bash);
    TreeNode* block;
    if (TreeNode* storage=AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch=&DAT_142d69678;
        block=storage;
    } else {
        block=0;
    }
    ChanceExpression randomBlockChance;
    randomBlockChance.evaluate=CombatAIFormulas_CalcBlockChance;
    RandomExpression randomBlockPredicate={RandomBoolChance,randomBlockChance};
    RandomNode* randomBlock;
    if (RandomNode* storage=AllocateNode<RandomNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch=&DAT_142d0de88;
        storage->expression=randomBlockPredicate;
        storage->enabled=true;
        randomBlock=storage;
    } else {
        randomBlock=0;
    }
    char randomBlockLabel[260];
    FormatTextBuffer(randomBlockLabel,sizeof(randomBlockLabel),"RandomNode - %s","Block");
    FixedString randomBlockName;
    BSFixedString_op_assign(&randomBlock->name,BSFixedString_ctor(&randomBlockName,randomBlockLabel));
    BSFixedString_dtor(&randomBlockName);
    CombatBehaviorTreeNode_AddChild(randomBlock,block);
    TreeBranch blockBranch;
    CombatBehaviorTree_AddNode(&blockBranch,"Block",block);
    TreeNode* offensive;
    if (TreeNode* storage=AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch=&DAT_142d695b8;
        offensive=storage;
    } else {
        offensive=0;
    }
    PairChanceExpression randomOffensiveChance;
    randomOffensiveChance.evaluate=CombatAIFormulas_CalcOffensiveBashChance;
    PairRandomExpression randomOffensivePredicate={RandomBoolChance,randomOffensiveChance};
    PairRandomNode* randomOffensive;
    if (PairRandomNode* storage=AllocateNode<PairRandomNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch=&DAT_142d698b8;
        storage->expression=randomOffensivePredicate;
        storage->enabled=true;
        randomOffensive=storage;
    } else {
        randomOffensive=0;
    }
    char randomOffensiveLabel[260];
    FormatTextBuffer(randomOffensiveLabel,sizeof(randomOffensiveLabel),"RandomNode - %s","Offensive Bash");
    FixedString randomOffensiveName;
    BSFixedString_op_assign(&randomOffensive->name,BSFixedString_ctor(&randomOffensiveName,randomOffensiveLabel));
    BSFixedString_dtor(&randomOffensiveName);
    CombatBehaviorTreeNode_AddChild(randomOffensive,offensive);
    TreeBranch offensiveBranch;
    CombatBehaviorTree_AddNode(&offensiveBranch,"Offensive Bash",offensive);
    TreeNode* defensive;
    if (TreeNode* storage=AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch=&DAT_142d695b8;
        defensive=storage;
    } else {
        defensive=0;
    }
    PairChanceExpression randomDefensiveChance;
    randomDefensiveChance.evaluate=CombatAIFormulas_CalcBashChance;
    PairRandomExpression randomDefensivePredicate={RandomBoolChance,randomDefensiveChance};
    PairRandomNode* randomDefensive;
    if (PairRandomNode* storage=AllocateNode<PairRandomNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch=&DAT_142d698b8;
        storage->expression=randomDefensivePredicate;
        storage->enabled=true;
        randomDefensive=storage;
    } else {
        randomDefensive=0;
    }
    char randomDefensiveLabel[260];
    FormatTextBuffer(randomDefensiveLabel,sizeof(randomDefensiveLabel),"RandomNode - %s","Bash");
    FixedString randomDefensiveName;
    BSFixedString_op_assign(&randomDefensive->name,BSFixedString_ctor(&randomDefensiveName,randomDefensiveLabel));
    BSFixedString_dtor(&randomDefensiveName);
    CombatBehaviorTreeNode_AddChild(randomDefensive,defensive);
    TreeBranch defensiveBranch;
    CombatBehaviorTree_AddNode(&defensiveBranch,"Bash",defensive);
    TreeNode* attack;
    if (TreeNode* storage=AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch=&DAT_142d694f8;
        attack=storage;
    } else {
        attack=0;
    }
    ChanceExpression randomAttackChance;
    randomAttackChance.evaluate=CombatAIFormulas_CalcBlockAttackChance;
    RandomExpression randomAttackPredicate={RandomBoolChance,randomAttackChance};
    RandomNode* randomAttack;
    if (RandomNode* storage=AllocateNode<RandomNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch=&DAT_142d0de88;
        storage->expression=randomAttackPredicate;
        storage->enabled=true;
        randomAttack=storage;
    } else {
        randomAttack=0;
    }
    char randomAttackLabel[260];
    FormatTextBuffer(randomAttackLabel,sizeof(randomAttackLabel),"RandomNode - %s","Block Attack");
    FixedString randomAttackName;
    BSFixedString_op_assign(&randomAttack->name,BSFixedString_ctor(&randomAttackName,randomAttackLabel));
    BSFixedString_dtor(&randomAttackName);
    CombatBehaviorTreeNode_AddChild(randomAttack,attack);
    TreeBranch attackBranch;
    CombatBehaviorTree_AddNode(&attackBranch,"Block Attack",attack);
    TreeNode* blockSelector;
    if (TreeNode* storage=AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch=&DAT_142d0acd8;
        blockSelector=storage;
    } else {
        blockSelector=0;
    }
    TreeNode* blockRepeat;
    if (TreeNode* storage=AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch=&DAT_142d0ac18;
        blockRepeat=storage;
    } else {
        blockRepeat=0;
    }
    TreeNode* selector;
    if (TreeNode* storage=AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch=&DAT_142d0d708;
        selector=storage;
    } else {
        selector=0;
    }
    ValueNode* mode;
    if (ValueNode* storage=AllocateNode<ValueNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch=&DAT_142d69858;
        storage->child=selector;
        storage->select=CombatBehaviorContextBlock_CheckShouldParry_2;
        mode=storage;
    } else {
        mode=0;
    }
    FixedString modeName;
    BSFixedString_op_assign(&selector->name,BSFixedString_ctor(&modeName,"Block/Parry Selector"));
    BSFixedString_dtor(&modeName);
    char modeLabel[260];
    FormatTextBuffer(modeLabel,sizeof(modeLabel),"ValueNode - %s","Block/Parry Selector");
    TreeBranch modeBranch;
    CombatBehaviorTree_AddNode(&modeBranch,modeLabel,mode);
    ContextNode* context;
    if (ContextNode* storage=AllocateNode<ContextNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch=&DAT_142d69438;
        storage->item=CombatBehaviorEquipContext_QEquippedItem;
        storage->attackType=1;
        context=storage;
    } else {
        context=0;
    }
    TreeBranch parryIdleBranch;
    TreeBranch* parryIdleBranchLink=CombatBehaviorTree_AddNode(&parryIdleBranch,"Parry Idle",parryIdle);
    TreeBranch* parryChildren=CombatBehaviorTree_TreeBuilder_op_convert(&parryBranch,parryIdleBranchLink);
    TreeBranch parrySelectorBranch;
    TreeBranch* parrySelectorBranchLink=CombatBehaviorTree_AddNode(&parrySelectorBranch,"Parry Selector",parrySelector);
    TreeBranch* parrySelectorChildren=CombatBehaviorTree_TreeBuilder_op_at(parrySelectorBranchLink,parryChildren);
    TreeBranch parryRepeatBranch;
    TreeBranch* parryRepeatBranchLink=CombatBehaviorTree_AddNode(&parryRepeatBranch,"Parry Repeat",parryRepeat);
    TreeBranch* parryRepeatChildren=CombatBehaviorTree_TreeBuilder_op_at(parryRepeatBranchLink,parrySelectorChildren);
    TreeBranch blockIdleBranch;
    TreeBranch* blockIdleBranchLink=CombatBehaviorTree_AddNode(&blockIdleBranch,"Block Idle",blockIdle);
    TreeBranch* blockChildren=CombatBehaviorTree_TreeBuilder_op_at(&blockBranch,&bashBranch);
    TreeBranch* attackChildren=CombatBehaviorTree_TreeBuilder_op_at(&attackBranch,&defensiveBranch);
    attackChildren=CombatBehaviorTree_TreeBuilder_op_convert(attackChildren,&offensiveBranch);
    attackChildren=CombatBehaviorTree_TreeBuilder_op_convert(attackChildren,blockChildren);
    attackChildren=CombatBehaviorTree_TreeBuilder_op_convert(attackChildren,&threatBranch);
    attackChildren=CombatBehaviorTree_TreeBuilder_op_convert(attackChildren,blockIdleBranchLink);
    TreeBranch blockSelectorBranch;
    TreeBranch* blockSelectorBranchLink=CombatBehaviorTree_AddNode(&blockSelectorBranch,"Block Selector",blockSelector);
    TreeBranch* blockSelectorChildren=CombatBehaviorTree_TreeBuilder_op_at(blockSelectorBranchLink,attackChildren);
    TreeBranch blockRepeatBranch;
    TreeBranch* blockRepeatBranchLink=CombatBehaviorTree_AddNode(&blockRepeatBranch,"Block Repeat",blockRepeat);
    TreeBranch* blockRepeatChildren=CombatBehaviorTree_TreeBuilder_op_at(blockRepeatBranchLink,blockSelectorChildren);
    blockRepeatChildren=CombatBehaviorTree_TreeBuilder_op_convert(blockRepeatChildren,parryRepeatChildren);
    TreeBranch* modeChildren=CombatBehaviorTree_TreeBuilder_op_at(&modeBranch,blockRepeatChildren);
    TreeBranch contextBranch;
    TreeBranch* contextBranchLink=CombatBehaviorTree_AddNode(&contextBranch,"Block Context",context);
    TreeBranch* contextChildren=CombatBehaviorTree_TreeBuilder_op_at(contextBranchLink,modeChildren);
    CombatBehaviorTree_CreateTree(tree,CombatBehaviorTree_TreeBuilder_GetNode(contextChildren));
    contextBranch.Release();
    modeBranch.Release();
    blockRepeatBranch.Release();
    blockSelectorBranch.Release();
    attackBranch.Release();
    defensiveBranch.Release();
    offensiveBranch.Release();
    blockBranch.Release();
    bashBranch.Release();
    threatBranch.Release();
    blockIdleBranch.Release();
    parryRepeatBranch.Release();
    parrySelectorBranch.Release();
    parryBranch.Release();
    parryIdleBranch.Release();
}

}   // namespace f4m_1410f31f0

// @f4 0x1410f4180
// <lambda_2de2799d301001fc936437099a2214e4>::operator()   combatbehaviorblock.cpp:122
namespace f4m_1410f4190 {
// The object whose field is tested.  src: reasoned name
struct Object {
    uint8_t m_pad00[0x08];
    void* m_pField08;   // +0x08
};

// The holder of the object pointer.  src: reasoned name
struct Self {
    Object* m_pObject;   // +0x00
};

// The comparison scale.  src: data in the executable
extern "C" float DEG_90_f;

// Reports whether the point is within the scaled limit.  src: traced callee
extern "C" bool Actor_IsPointInAimCone(void* pObject, void* pPoint, float fLimit);

// Tells whether the point is closer than the limit.  src: reasoned name
int lambda_2de2799d_op_call(Self* self, void* pPoint)
{
    Object* pObject = *(Object**)self;
    void* pField = pObject->m_pField08;
    return !Actor_IsPointInAimCone(pField, (char*)pPoint + 0x18, DEG_90_f);
}
}   // namespace f4m_1410f4190

// @f4 0x1410f41c0
// <lambda_70dcb42e872a0d23967c879627000ff0>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1410f41d0 {
struct Manager1410f41d0 {
    char pad000[0x200];
    char handles[8];  // 200
};
extern Manager1410f41d0* DAT_1438ccfd8;
// Register (id, object) in the manager's handle table.
void BSResource_Streamer_RescheduleEntry_2(void* handles, void* object, uint32_t id);

// Visitor: register each object under the visitor's id; always continue (returns 0 = keep going).
struct Visitor1410f41d0 {
    uint32_t id;

    bool lambda_70dcb42e_op_call(void* const* object);
};

bool Visitor1410f41d0::lambda_70dcb42e_op_call(void* const* object)
{
    if (*object != NULL)
    {
        BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd8->handles, *object, id);
    }
    return false;
}
}   // namespace f4m_1410f41d0

// @f4 0x1410f4240
// <lambda_d6089f214d417e79f88dfa8c8dbdc109>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1410f4250 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_d6089f21_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1410f4250

// @f4 0x1410f42d0
// <lambda_18fbf93be64c5403e88bd5c7f7bbaaf8>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1410f42e0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_18fbf93b_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1410f42e0

// @f4 0x1410f42f0
// <lambda_18fbf93be64c5403e88bd5c7f7bbaaf8>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1410f4300 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* owner, void* entry);

bool lambda_18fbf93b(void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1410f4300

// @f4 0x1410f4340
// <lambda_6de60942933aeb7b389290d1224d0197>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1410f4350 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_6de60942_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1410f4350

// @f4 0x1410f4390
// <lambda_6de60942933aeb7b389290d1224d0197>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1410f43a0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_6de60942(ManagedObject* const& object)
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
}   // namespace f4m_1410f43a0

// @f4 0x1410f43f0
// CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextBlock,bool (__cdecl CombatBehaviorContextBlock::*)(void)const> >::operator<unsigned int> unsigned int   combatbehaviorexpression.h:63
namespace f4m_1410f4400 {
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
class CombatBehaviorContextBlock {};
template<class Context, class FunctionType> class CombatBehaviorMemberFunc { public: FunctionType Function; };
template<class E> class CombatBehaviorExpression {
public:
    E Expression;
    template<class T> operator T() const;
};
template<class Context> inline Context* CurrentBehaviorContext() {
    CombatBehaviorThread::ObjectPtr c = CombatBehaviorThread::Current()->ContextPtr;
    return reinterpret_cast<Context*>(c.pThread->Stack.pBuffer + c.pThread->StackFrameArray.data()[c.uiStackIndex].offset);
}
// src: PC_PDB_2019 0x1410f4400
template<> template<>
CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextBlock, bool (CombatBehaviorContextBlock::*)() const> >::operator unsigned int() const {
    return (CurrentBehaviorContext<CombatBehaviorContextBlock>()->*Expression.Function)();
}
}   // namespace f4m_1410f4400

// @f4 0x1410f4450
// CombatBehaviorMemberFunc<CombatBehaviorContextBlock,bool (__cdecl CombatBehaviorContextBlock::*)(void)const>::operator<unsigned int> unsigned int   combatbehaviorexpression.h:144
namespace f4m_1410f4460 {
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
class CombatBehaviorContextBlock {};
template<class Context, class FunctionType> class CombatBehaviorMemberFunc {
public:
    FunctionType Function;
    template<class T> operator T() const;
};
template<class Context> inline Context* CurrentBehaviorContext() {
    CombatBehaviorThread::ObjectPtr c = CombatBehaviorThread::Current()->ContextPtr;
    return reinterpret_cast<Context*>(c.pThread->Stack.pBuffer + c.pThread->StackFrameArray.data()[c.uiStackIndex].offset);
}
// src: PC_PDB_2019 0x1410f4460
template<> template<>
CombatBehaviorMemberFunc<CombatBehaviorContextBlock, bool (CombatBehaviorContextBlock::*)() const>::operator unsigned int() const {
    return (CurrentBehaviorContext<CombatBehaviorContextBlock>()->*Function)();
}
}   // namespace f4m_1410f4460

// @f4 0x1410f44b0
// CombatBehaviorExpression<CombatBehaviorFunc2<float (__cdecl*)(Actor *,Actor *),CombatBehaviorTree::CombatBehaviorAttacker,CombatBehaviorTree::CombatBehaviorTarget> >::operator<float> float   combatbehaviorexpression.h:63
namespace f4m_1410f44c0 {
extern "C" void* CombatBehaviorTree_CombatBehaviorTarget_op_convert(void* self);
extern "C" void* CombatBehaviorTree_CombatBehaviorAttacker_op_convert(void* self);

extern "C" void CombatBehaviorExpression_op_lessfloat(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    void* a = CombatBehaviorTree_CombatBehaviorTarget_op_convert(p + 9);
    void* b = CombatBehaviorTree_CombatBehaviorAttacker_op_convert(p + 8);
    void (*fn)(void*, void*) = reinterpret_cast<void (*)(void*, void*)>(*reinterpret_cast<void**>(self));
    fn(b, a);
}
}   // namespace f4m_1410f44c0

// @f4 0x1410f44f0
// CombatBehaviorFunc2<float (__cdecl*)(Actor *,Actor *),CombatBehaviorTree::CombatBehaviorAttacker,CombatBehaviorTree::CombatBehaviorTarget>::operator<float> float   combatbehaviorexpression.h:113
namespace f4m_1410f4500 {
extern "C" void* CombatBehaviorTree_CombatBehaviorTarget_op_convert(void* self);
extern "C" void* CombatBehaviorTree_CombatBehaviorAttacker_op_convert(void* self);

extern "C" void CombatBehaviorFunc2_op_lessfloat(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    void* a = CombatBehaviorTree_CombatBehaviorTarget_op_convert(p + 9);
    void* b = CombatBehaviorTree_CombatBehaviorAttacker_op_convert(p + 8);
    void (*fn)(void*, void*) = reinterpret_cast<void (*)(void*, void*)>(*reinterpret_cast<void**>(self));
    fn(b, a);
}
}   // namespace f4m_1410f4500

// @f4 0x1410f4530
// CombatBehaviorExpression<CombatBehaviorFunc1<bool (__cdecl*)(float),CombatBehaviorExpression<CombatBehaviorFunc2<float (__cdecl*)(Actor *,Actor *),CombatBehaviorTree::CombatBehaviorAttacker,CombatBeha   combatbehaviorexpression.h:63
namespace f4m_1410f4540 {
extern "C" void* CombatBehaviorTree_CombatBehaviorTarget_op_convert(void* self);
extern "C" void* CombatBehaviorTree_CombatBehaviorAttacker_op_convert(void* self);

struct FUN_1410f4540_Struct {
    void* unk00;
    void* unk08;
    uint8_t unk10[0x11];
};

extern "C" void CombatBehaviorExpression_op_lessbool(FUN_1410f4540_Struct* self)
{
    void* a = CombatBehaviorTree_CombatBehaviorTarget_op_convert(reinterpret_cast<uint8_t*>(self) + 0x11);
    void* b = CombatBehaviorTree_CombatBehaviorAttacker_op_convert(reinterpret_cast<uint8_t*>(self) + 0x10);
    typedef void (*Fn)(void*, void*);
    Fn fn = reinterpret_cast<Fn>(self->unk08);
    fn(b, a);
    typedef void (*Fn0)();
    Fn0 tail = reinterpret_cast<Fn0>(self->unk00);
    tail();
}
}   // namespace f4m_1410f4540

// @f4 0x1410f4570
// CombatBehaviorFunc1<bool (__cdecl*)(float),CombatBehaviorExpression<CombatBehaviorFunc2<float (__cdecl*)(Actor *,Actor *),CombatBehaviorTree::CombatBehaviorAttacker,CombatBehaviorTree::CombatBehaviorT   combatbehaviorexpression.h:99
namespace f4m_1410f4580 {
extern "C" void* CombatBehaviorTree_CombatBehaviorTarget_op_convert(void* self);
extern "C" void* CombatBehaviorTree_CombatBehaviorAttacker_op_convert(void* self);

struct FUN_1410f4540_Struct {
    void* unk00;
    void* unk08;
    uint8_t unk10[0x11];
};

extern "C" void CombatBehaviorFunc1_op_lessbool(FUN_1410f4540_Struct* self)
{
    void* a = CombatBehaviorTree_CombatBehaviorTarget_op_convert(reinterpret_cast<uint8_t*>(self) + 0x11);
    void* b = CombatBehaviorTree_CombatBehaviorAttacker_op_convert(reinterpret_cast<uint8_t*>(self) + 0x10);
    typedef void (*Fn)(void*, void*);
    Fn fn = reinterpret_cast<Fn>(self->unk08);
    fn(b, a);
    typedef void (*Fn0)();
    Fn0 tail = reinterpret_cast<Fn0>(self->unk00);
    tail();
}
}   // namespace f4m_1410f4580

// @f4 0x1410f46c0
// CombatBehaviorTree::AddValueNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextBlock,bool (__cdecl CombatBehaviorContextBlock::*)(void)const> > >   combatbehaviortree.h:72
namespace f4m_1410f46d0 {
void CombatBehaviorTree_AddValueNodeT(void* apThis);

void* CombatBehaviorTree_AddValueNode(void* apThis)
{
	CombatBehaviorTree_AddValueNodeT(apThis);
	return apThis;
}
}   // namespace f4m_1410f46d0

// @f4 0x1410f46e0
// CombatBehaviorTree::AddValueNodeT<unsigned int,CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextBlock,bool (__cdecl CombatBehaviorContextBlock::*)(void)const> > >   combatbehaviortree.inl:86
namespace f4m_1410f46f0 {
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
extern char DAT_142d69858;

void MemoryManager_UpdateInitState(Allocator* allocator, int* guard);
void* MemoryManager_Allocate(Allocator* allocator, size_t size, uint32_t alignment, bool flag);
void CombatBehaviorTreeNode_ctor(Node* node);
FixedString* BSFixedString_ctor(FixedString* string, const char* text);
void BSFixedString_op_assign(FixedString* target, FixedString* source);
void BSFixedString_dtor(FixedString* string);
int BSsprintf(char* buffer, size_t size, const char* format, ...);
void CombatBehaviorTree_AddNode(void* result, const char* text, Node* node);

// Builds a node, registers the name on the owner and hands the node to the result.
void* CombatBehaviorTree_AddValueNodeT(void* result, const char* name, void** value, Owner* owner)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    Node* memory = static_cast<Node*>(MemoryManager_Allocate(&DAT_1438cc980, 0x38, 0, false));
    Node* node;
    if (memory) {
        CombatBehaviorTreeNode_ctor(memory);
        memory->vtable = &DAT_142d69858;
        memory->field_28 = owner;
        memory->field_30 = *value;
        node = memory;
    } else {
        node = 0;
    }
    FixedString string;
    BSFixedString_op_assign(&owner->field_08, BSFixedString_ctor(&string, name));
    BSFixedString_dtor(&string);
    char buffer[0x104];
    BSsprintf(buffer, 0x104, "ValueNode - %s", name);
    CombatBehaviorTree_AddNode(result, buffer, node);
    return result;
}
}   // namespace f4m_1410f46f0

// @f4 0x1410f47d0
// CombatBehaviorStack::Allocate<CombatBehaviorBash>   combatbehaviorstack.inl:74
namespace f4m_1410f47e0 {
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
}   // namespace f4m_1410f47e0

// @f4 0x1410f4820
// CombatBehaviorStack::Allocate<CombatBehaviorBlock>   combatbehaviorstack.inl:74
namespace f4m_1410f4830 {
// An append-only byte buffer.
struct Buffer {
    uint8_t* data;      // 0x00
    uint32_t capacity;  // 0x08
    uint32_t size;      // 0x0C
};

// A position inside a buffer: the buffer and a byte offset.
struct Cursor {
    Buffer* buffer;   // 0x00
    uint32_t offset;  // 0x08
};

void CombatBehaviorStack_CheckBuffer(Buffer* buffer, uint32_t newSize);

Cursor* CombatBehaviorStack_Allocate_2(Buffer* __restrict buffer, Cursor* __restrict result)
{
    uint32_t newSize = buffer->size + 24;

    CombatBehaviorStack_CheckBuffer(buffer, newSize);

    uint32_t offset = buffer->size;
    result->buffer = buffer;
    result->offset = offset;
    buffer->size = newSize;

    float* values = (float*)(buffer->data + offset);
    if (values) {
        values[0] = -3.402823466e+38f;
        values[1] = -3.402823466e+38f;
        values[2] = -3.402823466e+38f;
        values[3] = -3.402823466e+38f;
        values[4] = -3.402823466e+38f;
        values[5] = -3.402823466e+38f;
    }

    return result;
}
}   // namespace f4m_1410f4830

// @f4 0x1410f48a0
// CombatBehaviorStack::Allocate<CombatBehaviorBlockAttack>   combatbehaviorstack.inl:74
namespace f4m_1410f48b0 {
// CombatBehaviorStack_Allocate_3: appends a new 16-byte record to a byte buffer: makes room for it (CombatBehaviorStack_CheckBuffer), builds it in place
// (four floats at the lowest finite value) and returns a handle of the buffer and the record's offset. The buffer, the record and the handle are private stand-ins in own words; the record's fields are named by
// their offsets.

struct Record
{
    Record() : unknown00(-FLT_MAX), unknown04(-FLT_MAX), unknown08(-FLT_MAX), unknown0c(-FLT_MAX) {}

    float unknown00;
    float unknown04;
    float unknown08;
    float unknown0c;
};

struct ByteBuffer;

struct RecordHandle
{
    ByteBuffer* buffer;
    uint32_t offset;
};

struct ByteBuffer
{
    RecordHandle CombatBehaviorStack_Allocate_3();
    void CombatBehaviorStack_CheckBuffer(uint32_t size);   // makes room for the given size

    uint8_t* data;
    uint32_t unknown008;
    uint32_t size;
};

RecordHandle ByteBuffer::CombatBehaviorStack_Allocate_3()
{
    uint32_t newSize = size + sizeof(Record);
    CombatBehaviorStack_CheckBuffer(newSize);
    RecordHandle handle = { this, size };
    size = newSize;
    new (data + handle.offset) Record;
    return handle;
}
}   // namespace f4m_1410f48b0

// @f4 0x1410f4910
// CombatBehaviorStack::Allocate<CombatBehaviorBlockThreat>   combatbehaviorstack.inl:74
namespace f4m_1410f4920 {
// Appends a 16-byte slot initialized to four -FLT_MAX values and returns a handle (buffer, offset) to it.

struct SlotBuffer;

struct LowestFloats
{
	LowestFloats() : a(-3.402823466e+38f), b(-3.402823466e+38f), c(-3.402823466e+38f), d(-3.402823466e+38f) {}

	float a;  // 00
	float b;  // 04
	float c;  // 08
	float d;  // 0C
};

struct SlotHandle
{
	SlotBuffer* buffer;  // 00
	uint32_t offset;     // 08
};

struct SlotBuffer
{
	void CombatBehaviorStack_CheckBuffer(uint32_t a_size) throw();
	SlotHandle CombatBehaviorStack_Allocate_4();

	char* data;      // 00
	uint32_t unk08;  // 08
	uint32_t size;   // 0C
};

SlotHandle SlotBuffer::CombatBehaviorStack_Allocate_4()
{
	uint32_t newSize = size + 16;
	CombatBehaviorStack_CheckBuffer(newSize);
	uint32_t offset = size;
	SlotHandle handle;
	handle.buffer = this;
	handle.offset = offset;
	size = newSize;
	new (data + offset) LowestFloats();
	return handle;
}
}   // namespace f4m_1410f4920

// @f4 0x1410f49f0
// CombatBehaviorStack::Allocate<CombatBehaviorContextBlock,CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext,NiPointer<CombatInventoryItem> const & (__cdecl CombatBehaviorEqui   combatbehaviorstack.inl:99
namespace f4m_1410f4a00 {
struct Info {
    uint8_t pad0[0x18];
    uint32_t size;
};

struct Entry {
    uint64_t a;
    uint32_t offset;
    uint32_t pad;
};

struct Table {
    uint8_t* base;
    uint64_t pad8;
    uint32_t flags;
    uint32_t pad14;
    Entry* ptr;
};

struct ThreadData {
    uint8_t pad0[0x128];
    Table* table;
    volatile uint64_t index;
};

extern int _tls_index;
extern __declspec(thread) ThreadData* CombatBehaviorController_pCurrentThread;

struct Ret {
    void* buf;
    uint32_t offset;
};

struct Callback {
    void** (*fn)(void*);
};

struct Buffer {
    uint8_t* data;
    uint32_t pad8;
    uint32_t used;

    Ret CombatBehaviorStack_Allocate_5(Callback* cb, uint32_t* arg);
};

Info* BSTSingletonImplicit_QInstance(Buffer* b) throw();
void CombatBehaviorStack_CheckBuffer(Buffer* b, uint32_t size) throw();
void CombatBehaviorContextMelee_ctor(void* p, void* val, uint32_t type) throw();

static inline uint32_t Align4(uint32_t v)
{
    return (v + 3) & 0xfffffffc;
}

Ret Buffer::CombatBehaviorStack_Allocate_5(Callback* cb, uint32_t* arg)
{
    Info* info = BSTSingletonImplicit_QInstance(this);
    uint32_t newUsed = Align4(Align4(info->size) + 0x70) + this->used;
    CombatBehaviorStack_CheckBuffer(this, newUsed);
    uint32_t oldUsed = this->used;
    this->used = newUsed;
    Ret r;
    r.buf = this;
    r.offset = oldUsed;
    uint8_t* ptr = this->data + oldUsed;
    if (ptr) {
        ThreadData* td = CombatBehaviorController_pCurrentThread;
        Table* table = td->table;
        uint64_t idx64 = td->index;
        uint32_t idx = (uint32_t)idx64;
        Entry* entries = (table->flags & 0x80000000) ? (Entry*)&table->ptr : table->ptr;
        void* item = table->base + entries[idx].offset;
        void** res = cb->fn(item);
        CombatBehaviorContextMelee_ctor(ptr, *res, *arg);
    }
    return r;
}
}   // namespace f4m_1410f4a00

// @f4 0x1410f4ac0
// CombatBehaviorStack::Allocate<CombatBehaviorParry>   combatbehaviorstack.inl:74
namespace f4m_1410f4ad0 {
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
}   // namespace f4m_1410f4ad0

// @f4 0x1410f4b10
// CombatBehaviorTree::CreateConditionalNode<CombatBehaviorExpression<CombatBehaviorFunc1<bool (__cdecl*)(float),CombatBehaviorExpression<CombatBehaviorFunc2<float (__cdecl*)(Actor *,Actor *),CombatBehav   combatbehaviortree.inl:178
namespace f4m_1410f4b20 {
struct Actor;
struct BehaviorNode;
struct StringEntry;
struct MemoryManager;

typedef bool (*ThresholdPredicate)(float value);
typedef float (*ActorComparison)(Actor* attacker, Actor* target);

struct ActorOperands
{
    uint64_t selectionState;
};

struct PredicateExpression
{
    ThresholdPredicate predicate;
    ActorComparison comparison;
    ActorOperands operands;
};

struct ConditionalNode
{
    const void* dispatch;
    StringEntry* name;
    BehaviorNode* parent;
    BehaviorNode** children;
    uint32_t childCount;
    PredicateExpression expression;
    bool inverted;
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern const char DAT_142d698b8;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void CombatBehaviorTreeNode_ctor(ConditionalNode* node);

ConditionalNode* CombatBehaviorTree_CreateConditionalNode(const PredicateExpression& expression, bool inverted)
{
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    ConditionalNode* node = static_cast<ConditionalNode*>(
        MemoryManager_Allocate(&DAT_1438cc980, sizeof(ConditionalNode), 0, false));
    if (node)
    {
        CombatBehaviorTreeNode_ctor(node);
        node->dispatch = &DAT_142d698b8;
        node->expression = expression;
        node->inverted = inverted;
        return node;
    }
    return 0;
}
}   // namespace f4m_1410f4b20

// @f4 0x1410f4bb0
// CombatBehaviorTree::CreateContext<CombatBehaviorContextBlock,CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext,NiPointer<CombatInventoryItem> const & (__cdecl CombatBehavior   combatbehaviortree.inl:205
namespace f4m_1410f4bc0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
extern char DAT_142d69438[];
void CombatBehaviorTreeNode_ctor(void*);
void MemoryManager_UpdateInitState(void*, void*);
void* MemoryManager_Allocate(void*, size_t, int, bool);

void* CombatBehaviorTree_CreateContext(void* apArg1, void* apArg2, int apArg3)
{
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    void* rbx = MemoryManager_Allocate(DAT_1438cc980, 0x38, 0, false);
    if (rbx)
    {
        CombatBehaviorTreeNode_ctor(rbx);
        *(void**)rbx = (void*)DAT_142d69438;
        *(void**)((char*)rbx + 0x28) = *(void**)apArg1;
        *(int*)((char*)rbx + 0x30) = *(int*)apArg2;
        return rbx;
    }
    return rbx;
}
}   // namespace f4m_1410f4bc0

// @f4 0x1410f4c40
// CombatBehaviorTree::CreateExpression<float (__cdecl*)(Actor *,Actor *),CombatBehaviorTree::CombatBehaviorAttacker,CombatBehaviorTree::CombatBehaviorTarget>   combatbehaviortree.inl:287
namespace f4m_1410f4c50 {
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
}   // namespace f4m_1410f4c50

// @f4 0x1410f4c90
// CombatBehaviorTree::CreateObject<CombatBehaviorBash>   combatbehaviortree.inl:100
namespace f4m_1410f4ca0 {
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

class CombatBehaviorBash;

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

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorBash>::Create();
}   // namespace f4m_1410f4ca0

// @f4 0x1410f4d00
// CombatBehaviorTree::CreateObject<CombatBehaviorBlock>   combatbehaviortree.inl:100
namespace f4m_1410f4d10 {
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

class CombatBehaviorBlock;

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

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorBlock>::Create();
}   // namespace f4m_1410f4d10

// @f4 0x1410f4d70
// CombatBehaviorTree::CreateObject<CombatBehaviorBlockAttack>   combatbehaviortree.inl:100
namespace f4m_1410f4d80 {
struct MemoryManager;

struct BlockAttackNode {
    const void* dispatch;
    void* configuration;
    BlockAttackNode* parent;
    const char* name;
    uint32_t flags;
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern const void* const DAT_142d694f8[];

extern void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
extern BlockAttackNode* CombatBehaviorTreeNode_ctor(BlockAttackNode* node);

BlockAttackNode* CombatBehaviorTree_CreateObject() {
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    BlockAttackNode* node = static_cast<BlockAttackNode*>(
        MemoryManager_Allocate(&DAT_1438cc980, sizeof(BlockAttackNode), 0, false));
    if (node) {
        CombatBehaviorTreeNode_ctor(node);
        node->dispatch = DAT_142d694f8;
        return node;
    }
    return 0;
}
}   // namespace f4m_1410f4d80

// @f4 0x1410f4de0
// CombatBehaviorTree::CreateObject<CombatBehaviorBlockThreat>   combatbehaviortree.inl:100
namespace f4m_1410f4df0 {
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

class CombatBehaviorBlockThreat;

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

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorBlockThreat>::Create();
}   // namespace f4m_1410f4df0

// @f4 0x1410f4e50
// CombatBehaviorTree::CreateObject<CombatBehaviorParry>   combatbehaviortree.inl:100
namespace f4m_1410f4e60 {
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

class CombatBehaviorParry;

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

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorParry>::Create();
}   // namespace f4m_1410f4e60

// @f4 0x1410f4f00
// CombatBehaviorStack::Deallocate<CombatBehaviorContextBlock>   combatbehaviorstack.inl:138
namespace f4m_1410f4f10 {
// src: reasoned (an entry header; its name length at 0x18)
struct EntryInfo_1410f4f10
{
    uint8_t  unk00[0x18];
    uint32_t nameLength; // 0x18
};

void CombatBehaviorContextMelee_dtor(void* entry); // destroys an entry in place

// src: reasoned (a stack of variable-size entries)
struct EntryStack_1410f4f10
{
    void                 CombatBehaviorStack_Deallocate();
    EntryInfo_1410f4f10* BSTSingletonImplicit_QInstance();

    uint8_t* base; // 0x00
    uint32_t unk08;
    uint32_t top;  // 0x0C, offset of the end of the last entry
};

// Pops the top entry: destroys it and moves the top back by its padded size.
void EntryStack_1410f4f10::CombatBehaviorStack_Deallocate()
{
    uint32_t size = ((BSTSingletonImplicit_QInstance()->nameLength + 3) & ~3u) + 0x70;
    CombatBehaviorContextMelee_dtor(base + (top - size));
    top -= (size + 3) & ~3u;
}
}   // namespace f4m_1410f4f10

// @f4 0x1410f4f50
// BSTArray<NiPointer<CombatThreat>,BSTArrayHeapAllocator>::ForEach<<lambda_2de2799d301001fc936437099a2214e4> >   bstarray.h:712
namespace f4m_1410f4f60 {
extern float DEG_90_f;

struct Element
{
    uint8_t unk00[0x18];
    float position[3];
};

struct Tester
{
    bool Actor_IsPointInAimCone(const float* position, float radius);
};

struct TestContext
{
    void* unk00;
    Tester* tester;

    Tester* GetTester() const { return tester; }
};

struct TestVisitor
{
    TestContext* context;
    int operator()(Element* element) const
    {
        return !context->GetTester()->Actor_IsPointInAimCone(element->position, DEG_90_f);
    }
};

struct ElementArray : BSTArrayHeapAllocator, BSTArrayBase
{
    Element** begin() { return size == 0 ? 0 : static_cast<Element**>(data); }
    Element** end() { return size == 0 ? 0 : static_cast<Element**>(data) + size; }

    int BSTArray_ForEach(const TestVisitor& visitor);
};

int ElementArray::BSTArray_ForEach(const TestVisitor& visitor)
{
    int result = 1;
    for (Element* element : *this)
    {
        result = visitor(element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_1410f4f60

// @f4 0x1410f51b0
// CombatBehaviorStack::GetObjectSize<CombatBehaviorContextBlock>   combatbehaviorstack.h:97
namespace f4m_1410f51c0 {
struct UnkStruct_140879730 {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
};

extern "C" UnkStruct_140879730* BSTSingletonImplicit_QInstance();

extern "C" uint32_t CombatBehaviorStack_GetObjectSize()
{
    UnkStruct_140879730* ptr = BSTSingletonImplicit_QInstance();
    uint32_t val = ptr->unk18;
    val += 3;
    val &= 0xfffffffc;
    val += 0x70;
    return val;
}
}   // namespace f4m_1410f51c0

// @f4 0x1410f51d0
// CombatBehaviorStackUtilities::GetObjectSize<CombatBehaviorContextBlock>   combatbehaviorstack.h:50
namespace f4m_1410f51e0 {
struct UnkStruct_140879730 {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
};

extern "C" UnkStruct_140879730* BSTSingletonImplicit_QInstance();

extern "C" uint32_t CombatBehaviorStackUtilities_GetObjectSize()
{
    UnkStruct_140879730* ptr = BSTSingletonImplicit_QInstance();
    uint32_t val = ptr->unk18;
    val += 3;
    val &= 0xfffffffc;
    val += 0x70;
    return val;
}
}   // namespace f4m_1410f51e0

// @f4 0x1410f52b0
// CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorFunc1<bool (__cdecl*)(float),CombatBehaviorExpression<CombatBehaviorFunc2<float (__cdecl*)(Actor *,Actor *),CombatBehaviorTree:   combatbehaviortreenode.h:224
namespace f4m_1410f52c0 {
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

extern void* DAT_142d698b8[];
void CombatBehaviorTreeNode_ctor();

Object* CombatBehaviorTreeConditionalNode_ctor(Object* apThis, Arg1* apArg1, unsigned char auiArg2)
{
	CombatBehaviorTreeNode_ctor();
	apThis->pVtable = DAT_142d698b8;
	apThis->u28 = apArg1->u0;
	apThis->u30 = apArg1->u8;
	apThis->u38 = apArg1->u10;
	apThis->u40 = (unsigned char)((unsigned char)auiArg2);
	return apThis;
}
}   // namespace f4m_1410f52c0

// @f4 0x1410f5310
// CombatBehaviorTreeCreateContextNode2<CombatBehaviorContextBlock,CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext,NiPointer<CombatInventoryItem> const & (__cdecl CombatBehav   combatbehaviortreenode.h:363
namespace f4m_1410f5320 {
extern "C" void CombatBehaviorTreeNode_ctor(void* self);
extern "C" void* DAT_142d69438;

struct FUN_1410f5320_Struct
{
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint32_t unk30;
};

extern "C" FUN_1410f5320_Struct* CombatBehaviorTreeCreateContextNode2_ctor(FUN_1410f5320_Struct* self, uint64_t* src, uint32_t* value)
{
    CombatBehaviorTreeNode_ctor(self);
    self->vtable = &DAT_142d69438;
    self->unk28 = *src;
    self->unk30 = *value;
    return self;
}
}   // namespace f4m_1410f5320

// @f4 0x1410f5360
// CombatBehaviorTreeCreateContextNode<CombatBehaviorContextBlock>::CombatBehaviorTreeCreateContextNode<CombatBehaviorContextBlock>
namespace f4m_1410f5370 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d693d8[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeCreateContextNode_ctor();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeCreateContextNode_ctor()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = DAT_142d693d8;
    return this;
}
}   // namespace f4m_1410f5370

// @f4 0x1410f5390
// CombatBehaviorTreeNodeObject<CombatBehaviorBash>::CombatBehaviorTreeNodeObject<CombatBehaviorBash>
namespace f4m_1410f53a0 {
struct DispatchObject1410f53a0 { const void* dispatch; };
extern const char DAT_142d695b8[];
void CombatBehaviorTreeNode_ctor(DispatchObject1410f53a0* self);

DispatchObject1410f53a0* CombatBehaviorTreeNodeObject_ctor(DispatchObject1410f53a0* self)
{
    CombatBehaviorTreeNode_ctor(self);
    self->dispatch = DAT_142d695b8;
    return self;
}
}   // namespace f4m_1410f53a0

// @f4 0x1410f53c0
// CombatBehaviorTreeNodeObject<CombatBehaviorBlock>::CombatBehaviorTreeNodeObject<CombatBehaviorBlock>
namespace f4m_1410f53d0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d69678[];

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
    vftable = DAT_142d69678;
    return this;
}
}   // namespace f4m_1410f53d0

// @f4 0x1410f53f0
// CombatBehaviorTreeNodeObject<CombatBehaviorBlockAttack>::CombatBehaviorTreeNodeObject<CombatBehaviorBlockAttack>
namespace f4m_1410f5400 {
struct DispatchObject1410f5400 { const void* dispatch; };
extern const char DAT_142d694f8[];
void CombatBehaviorTreeNode_ctor(DispatchObject1410f5400* self);

DispatchObject1410f5400* CombatBehaviorTreeNodeObject_ctor_3(DispatchObject1410f5400* self)
{
    CombatBehaviorTreeNode_ctor(self);
    self->dispatch = DAT_142d694f8;
    return self;
}
}   // namespace f4m_1410f5400

// @f4 0x1410f5420
// CombatBehaviorTreeNodeObject<CombatBehaviorBlockThreat>::CombatBehaviorTreeNodeObject<CombatBehaviorBlockThreat>
namespace f4m_1410f5430 {
struct DispatchObject1410f5430 { const void* dispatch; };
extern const char DAT_142d69738[];
void CombatBehaviorTreeNode_ctor(DispatchObject1410f5430* self);

DispatchObject1410f5430* CombatBehaviorTreeNodeObject_ctor_4(DispatchObject1410f5430* self)
{
    CombatBehaviorTreeNode_ctor(self);
    self->dispatch = DAT_142d69738;
    return self;
}
}   // namespace f4m_1410f5430

// @f4 0x1410f5450
// CombatBehaviorTreeNodeObject<CombatBehaviorParry>::CombatBehaviorTreeNodeObject<CombatBehaviorParry>
namespace f4m_1410f5460 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d697f8[];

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
    vftable = DAT_142d697f8;
    return this;
}
}   // namespace f4m_1410f5460

// @f4 0x1410f5480
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorBash>::CombatBehaviorTreeNodeObjectBase<CombatBehaviorBash>
namespace f4m_1410f5490 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d69558[];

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
    vftable = DAT_142d69558;
    return this;
}
}   // namespace f4m_1410f5490

// @f4 0x1410f54b0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlock>::CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlock>
namespace f4m_1410f54c0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d69618[];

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
    vftable = DAT_142d69618;
    return this;
}
}   // namespace f4m_1410f54c0

// @f4 0x1410f54e0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlockAttack>::CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlockAttack>
namespace f4m_1410f54f0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d69498[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeNodeObjectBase_ctor_3();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeNodeObjectBase_ctor_3()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = DAT_142d69498;
    return this;
}
}   // namespace f4m_1410f54f0

// @f4 0x1410f5510
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlockThreat>::CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlockThreat>
namespace f4m_1410f5520 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d696d8[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeNodeObjectBase_ctor_4();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeNodeObjectBase_ctor_4()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = DAT_142d696d8;
    return this;
}
}   // namespace f4m_1410f5520

// @f4 0x1410f5540
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorParry>::CombatBehaviorTreeNodeObjectBase<CombatBehaviorParry>
namespace f4m_1410f5550 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d69798[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeNodeObjectBase_ctor_5();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeNodeObjectBase_ctor_5()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = DAT_142d69798;
    return this;
}
}   // namespace f4m_1410f5550

// @f4 0x1410f5570
// CombatBehaviorTreeValueNodeT<unsigned int,CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextBlock,bool (__cdecl CombatBehaviorContextBlock::*)(void)const> > >::CombatBehaviorTreeV   combatbehaviortreenode.h:281
namespace f4m_1410f5580 {
struct BehaviorNode;
struct ContextBlock {};
struct StringEntry;

typedef bool (ContextBlock::*ContextPredicate)() const;

struct BehaviorValueNode
{
    const void* dispatch;
    StringEntry* name;
    BehaviorNode* parent;
    BehaviorNode** children;
    uint32_t childCount;
    uint64_t value;
    ContextPredicate predicate;
};

extern const char DAT_142d69858;

void CombatBehaviorTreeNode_ctor(BehaviorValueNode* node);

BehaviorValueNode* CombatBehaviorTreeValueNodeT_ctor(BehaviorValueNode* node, const ContextPredicate* predicate, uint64_t value)
{
    CombatBehaviorTreeNode_ctor(node);
    node->value = value;
    node->dispatch = &DAT_142d69858;
    node->predicate = *predicate;
    return node;
}
}   // namespace f4m_1410f5580

// @f4 0x1410f55c0
// CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextMelee,CombatBehaviorContextBase> >::CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<Comba
namespace f4m_1410f55d0 {
// Stand-ins for the array halves; their default constructors are BSTArrayHeapAllocator_ctor and BSTArrayBase_ctor
// (constructors listed in BSTArray.h, not declared there yet).
class ArrayAllocator_FUN_141b10fd0
{
public:
    ArrayAllocator_FUN_141b10fd0();

    void* data;
    uint32_t capacity;
};

class ArrayBase_FUN_141b10d00
{
public:
    ArrayBase_FUN_141b10d00();

    uint32_t size;
};

class Array_1410f55d0
{
public:
    Array_1410f55d0();

    ArrayAllocator_FUN_141b10fd0 allocator;   // 0x00
    ArrayBase_FUN_141b10d00 base;             // 0x10
};

Array_1410f55d0::Array_1410f55d0()
{
}
}   // namespace f4m_1410f55d0

// @f4 0x1410f5650
// CombatBehaviorContextBlock::CombatBehaviorContextBlock   combatbehaviorblock.h:29
namespace f4m_1410f5660 {
void CombatBehaviorContextMelee_ctor(void* apThis);

void* CombatBehaviorContextBlock_ctor(void* apThis)
{
	CombatBehaviorContextMelee_ctor(apThis);
	return apThis;
}
}   // namespace f4m_1410f5660

// @f4 0x1410f5670
// CombatBehaviorContextBlock::CombatBehaviorContextBlock   combatbehaviorblock.h:28
namespace f4m_1410f5680 {
void CombatBehaviorContextMelee_ctor_2(void* apThis);

void* CombatBehaviorContextBlock_ctor_2(void* apThis)
{
	CombatBehaviorContextMelee_ctor_2(apThis);
	return apThis;
}
}   // namespace f4m_1410f5680

// @f4 0x1410f5690
// CombatBehaviorTreeBlock::CombatBehaviorTreeBlock   combatbehaviorblock.cpp:37
namespace f4m_1410f56a0 {
// The behavior tree object constructed here; only its vtable pointer is touched directly.  src: RTTI
struct CombatBehaviorTreeBlock {
    const void* const* vtable;
};

// vtable of CombatBehaviorTreeBlock (src: RTTI)
extern const void* const DAT_142d69308[];

// CombatBehaviorTree base constructor (tree name).
void CombatBehaviorTree_ctor(void* tree, const char* name);

// src: RTTI + STRING "Block": constructor of CombatBehaviorTreeBlock
CombatBehaviorTreeBlock* ConstructCombatBehaviorTreeBlock(CombatBehaviorTreeBlock* tree)
{
    CombatBehaviorTree_ctor(tree, "Block");
    tree->vtable = DAT_142d69308;
    return tree;
}
}   // namespace f4m_1410f56a0

// @f4 0x1410f57b0
// CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextMelee,CombatBehaviorContextBase> >::~CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<Comb
namespace f4m_1410f57c0 {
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
}   // namespace f4m_1410f57c0

// @f4 0x1410f5810
// CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorFunc1<bool (__cdecl*)(float),CombatBehaviorExpression<CombatBehaviorFunc2<float (__cdecl*)(Actor *,Actor *),CombatBehaviorTree:
namespace f4m_1410f5820 {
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
}   // namespace f4m_1410f5820

// @f4 0x1410f5870
// CombatBehaviorTreeCreateContextNode2<CombatBehaviorContextBlock,CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext,NiPointer<CombatInventoryItem> const & (__cdecl CombatBehav
namespace f4m_1410f5880 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeCreateContextNode2_scalar_deleting_destructor(void* apArg1, int apArg2)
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
}   // namespace f4m_1410f5880

// @f4 0x1410f58d0
// CombatBehaviorTreeCreateContextNode<CombatBehaviorContextBlock>::`scalar deleting destructor'
namespace f4m_1410f58e0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorContextBlock;

template <class T> class CombatBehaviorTreeCreateContextNode;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeCreateContextNode<CombatBehaviorContextBlock>* object);  // CombatBehaviorTreeCreateContextNode<CombatBehaviorContextBlock>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeCreateContextNode<CombatBehaviorContextBlock>'s vtable, .?AV?$CombatBehaviorTreeCreateContextNode@VCombatBehaviorContextBlock@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeCreateContextNode<CombatBehaviorContextBlock>* object, unsigned int flags)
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
}   // namespace f4m_1410f58e0

// @f4 0x1410f5930
// CombatBehaviorTreeNodeObject<CombatBehaviorBash>::`scalar deleting destructor'
namespace f4m_1410f5940 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorBash;

template <class T> class CombatBehaviorTreeNodeObject;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObject<CombatBehaviorBash>* object);  // CombatBehaviorTreeNodeObject<CombatBehaviorBash>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObject<CombatBehaviorBash>'s vtable, .?AV?$CombatBehaviorTreeNodeObject@VCombatBehaviorBash@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObject<CombatBehaviorBash>* object, unsigned int flags)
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
}   // namespace f4m_1410f5940

// @f4 0x1410f5990
// CombatBehaviorTreeNodeObject<CombatBehaviorBlock>::`scalar deleting destructor'
namespace f4m_1410f59a0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorBlock;

template <class T> class CombatBehaviorTreeNodeObject;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObject<CombatBehaviorBlock>* object);  // CombatBehaviorTreeNodeObject<CombatBehaviorBlock>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObject<CombatBehaviorBlock>'s vtable, .?AV?$CombatBehaviorTreeNodeObject@VCombatBehaviorBlock@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObject<CombatBehaviorBlock>* object, unsigned int flags)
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
}   // namespace f4m_1410f59a0

// @f4 0x1410f59f0
// CombatBehaviorTreeNodeObject<CombatBehaviorBlockAttack>::`scalar deleting destructor'
namespace f4m_1410f5a00 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorBlockAttack;

template <class T> class CombatBehaviorTreeNodeObject;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObject<CombatBehaviorBlockAttack>* object);  // CombatBehaviorTreeNodeObject<CombatBehaviorBlockAttack>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObject<CombatBehaviorBlockAttack>'s vtable, .?AV?$CombatBehaviorTreeNodeObject@VCombatBehaviorBlockAttack@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObject<CombatBehaviorBlockAttack>* object, unsigned int flags)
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
}   // namespace f4m_1410f5a00

// @f4 0x1410f5a50
// CombatBehaviorTreeNodeObject<CombatBehaviorBlockThreat>::`scalar deleting destructor'
namespace f4m_1410f5a60 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorBlockThreat;

template <class T> class CombatBehaviorTreeNodeObject;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObject<CombatBehaviorBlockThreat>* object);  // CombatBehaviorTreeNodeObject<CombatBehaviorBlockThreat>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObject<CombatBehaviorBlockThreat>'s vtable, .?AV?$CombatBehaviorTreeNodeObject@VCombatBehaviorBlockThreat@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObject<CombatBehaviorBlockThreat>* object, unsigned int flags)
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
}   // namespace f4m_1410f5a60

// @f4 0x1410f5ab0
// CombatBehaviorTreeNodeObject<CombatBehaviorParry>::`scalar deleting destructor'
namespace f4m_1410f5ac0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorParry;

template <class T> class CombatBehaviorTreeNodeObject;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObject<CombatBehaviorParry>* object);  // CombatBehaviorTreeNodeObject<CombatBehaviorParry>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObject<CombatBehaviorParry>'s vtable, .?AV?$CombatBehaviorTreeNodeObject@VCombatBehaviorParry@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObject<CombatBehaviorParry>* object, unsigned int flags)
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
}   // namespace f4m_1410f5ac0

// @f4 0x1410f5b10
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorBash>::`scalar deleting destructor'
namespace f4m_1410f5b20 {
// CombatBehaviorTreeNodeObjectBase_scalar_deleting_destructor: deleting destructor. Runs the destructor body, then returns the object to its pool when bit 0 of
// a_flags asks for it, setting the pool up first if that has not happened yet.

struct PoolState
{
    int state;
};

struct InstancePool
{
    unsigned char pad00[0x10];
};

extern InstancePool DAT_1438cc980;
extern PoolState DAT_1438cce00;

void MemoryManager_UpdateInitState(InstancePool* a_pool, PoolState* a_state);
void MemoryManager_Deallocate(InstancePool* a_pool, void* a_block, int a_unk);

class CombatBashNode
{
public:
    virtual CombatBashNode* CombatBehaviorTreeNodeObjectBase_scalar_deleting_destructor(unsigned int a_flags);

    void CombatBehaviorTreeNode_dtor();
};

CombatBashNode* CombatBashNode::CombatBehaviorTreeNodeObjectBase_scalar_deleting_destructor(unsigned int a_flags)
{
    CombatBehaviorTreeNode_dtor();
    if (a_flags & 1) {
        if (DAT_1438cce00.state != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, this, 0);
    }
    return this;
}
}   // namespace f4m_1410f5b20

// @f4 0x1410f5b70
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlock>::`scalar deleting destructor'
namespace f4m_1410f5b80 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorBlock;

template <class T> class CombatBehaviorTreeNodeObjectBase;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlock>* object);  // CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlock>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlock>'s vtable, .?AV?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorBlock@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlock>* object, unsigned int flags)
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
}   // namespace f4m_1410f5b80

// @f4 0x1410f5bd0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlockAttack>::`scalar deleting destructor'
namespace f4m_1410f5be0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorBlockAttack;

template <class T> class CombatBehaviorTreeNodeObjectBase;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlockAttack>* object);  // CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlockAttack>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlockAttack>'s vtable, .?AV?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorBlockAttack@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlockAttack>* object, unsigned int flags)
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
}   // namespace f4m_1410f5be0

// @f4 0x1410f5c30
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlockThreat>::`scalar deleting destructor'
namespace f4m_1410f5c40 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorBlockThreat;

template <class T> class CombatBehaviorTreeNodeObjectBase;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlockThreat>* object);  // CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlockThreat>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlockThreat>'s vtable, .?AV?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorBlockThreat@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlockThreat>* object, unsigned int flags)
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
}   // namespace f4m_1410f5c40

// @f4 0x1410f5c90
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorParry>::`scalar deleting destructor'
namespace f4m_1410f5ca0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorParry;

template <class T> class CombatBehaviorTreeNodeObjectBase;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorParry>* object);  // CombatBehaviorTreeNodeObjectBase<CombatBehaviorParry>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorParry>'s vtable, .?AV?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorParry@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorParry>* object, unsigned int flags)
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
}   // namespace f4m_1410f5ca0

// @f4 0x1410f5cf0
// CombatBehaviorTreeValueNodeT<unsigned int,CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextBlock,bool (__cdecl CombatBehaviorContextBlock::*)(void)const> > >::`scalar deleting de
namespace f4m_1410f5d00 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorContextBlock;

template <class T> class CombatBehaviorExpression;

template <class T0, class T1> class CombatBehaviorMemberFunc;

template <class T0, class T1> class CombatBehaviorTreeValueNodeT;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextBlock, bool (CombatBehaviorContextBlock::*)() const>>>* object);  // CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextBlock, bool (CombatBehaviorContextBlock::*)() const>>>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextBlock, bool (CombatBehaviorContextBlock::*)() const>>>'s vtable, .?AV?$CombatBehaviorTreeValueNodeT@IV?$CombatBehaviorExpression@V?$CombatBehaviorMemberFunc@VCombatBehaviorContextBlock@@P81@EBA_NXZ@@@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextBlock, bool (CombatBehaviorContextBlock::*)() const>>>* object, unsigned int flags)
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
}   // namespace f4m_1410f5d00

// @f4 0x1410f5d50
// CombatBehaviorContextBlock::`scalar deleting destructor'
namespace f4m_1410f5d60 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void CombatBehaviorContextMelee_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorContextBlock_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    CombatBehaviorContextMelee_dtor(apArg1, apArg2);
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
}   // namespace f4m_1410f5d60

// @f4 0x1410f5db0
// CombatBehaviorContext<CombatBehaviorContextMelee>::Abort   combatbehaviorcontext.inl:23
namespace f4m_1410f5dc0 {
struct CombatBehaviorThreadState {
    uint8_t pad000[0x148];
    int32_t status;
    uint32_t pad14c;
    uint32_t flags;
    uint32_t pad154;
    uint64_t pad158;
    CombatBehaviorThreadState* parent;

    bool IsAborting() const { return ((flags >> 3) & 1) != 0; }
};

extern __declspec(thread) CombatBehaviorThreadState* CombatBehaviorController_pCurrentThread;

class CombatBehaviorContextMelee;

template <class T>
class CombatBehaviorContext {
public:
    void Fail();
};

// src: PC_PDB_2019 0x1410f5dc0
void CombatBehaviorContext_Abort(CombatBehaviorContext<CombatBehaviorContextMelee>* context) {
    CombatBehaviorThreadState* thread = CombatBehaviorController_pCurrentThread;
    if (thread->status == 2 && thread->IsAborting()) {
        CombatBehaviorThreadState* parent = thread->parent;
        if (!parent || parent->status != 2) {
            thread->status = 0;
            thread->flags &= ~8u;
        }
    }
    context->Fail();
}
}   // namespace f4m_1410f5dc0

// @f4 0x1410f5e20
// CombatBehaviorTreeCreateContextNode<CombatBehaviorContextBlock>::Abort   combatbehaviortreenode.inl:287
namespace f4m_1410f5e30 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread1410f5e30 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorContext_Abort(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode1410f5e30 {
    void CombatBehaviorTreeCreateContextNode_Abort(BehaviorThread1410f5e30* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode1410f5e30::CombatBehaviorTreeCreateContextNode_Abort(BehaviorThread1410f5e30* thread)
{
    CombatBehaviorContext_Abort(thread->stack + thread->frameOffset);
}
}   // namespace f4m_1410f5e30

// @f4 0x1410f5e30
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorBash>::Abort   combatbehaviortreenode.inl:48
namespace f4m_1410f5e40 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorBash;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorBash>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorBash>* node)
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace f4m_1410f5e40

// @f4 0x1410f5e60
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlock>::Abort   combatbehaviortreenode.inl:48
namespace f4m_1410f5e70 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorBlock;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlock>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlock>* node)
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace f4m_1410f5e70

// @f4 0x1410f5e90
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlockAttack>::Abort   combatbehaviortreenode.inl:48
namespace f4m_1410f5ea0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorBlockAttack;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlockAttack>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlockAttack>* node)
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace f4m_1410f5ea0

// @f4 0x1410f5ec0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlockThreat>::Abort   combatbehaviortreenode.inl:48
namespace f4m_1410f5ed0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorBlockThreat;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlockThreat>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlockThreat>* node)
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace f4m_1410f5ed0

// @f4 0x1410f5ef0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorParry>::Abort   combatbehaviortreenode.inl:48
namespace f4m_1410f5f00 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorParry;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorParry>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorParry>* node)
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace f4m_1410f5f00

// @f4 0x1410f5f20
// CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorFunc1<bool (__cdecl*)(float),CombatBehaviorExpression<CombatBehaviorFunc2<float (__cdecl*)(Actor *,Actor *),CombatBehaviorTree:   combatbehaviortreenode.inl:214
namespace f4m_1410f5f30 {
class Actor;
namespace CombatBehaviorTree {
// Picks the attacking actor of a behavior.  src: RTTI
class CombatBehaviorAttacker {
public:
    Actor* CombatBehaviorTree_CombatBehaviorAttacker_op_convert();
};
// Picks the target actor of a behavior.  src: RTTI
class CombatBehaviorTarget {
public:
    Actor* CombatBehaviorTree_CombatBehaviorTarget_op_convert();
};
}

struct CombatBehaviorContext;
void CombatBehaviorThread_Ascend(CombatBehaviorContext* context);
void CombatBehaviorThread_Descend(CombatBehaviorContext* context, uint32_t child);

// A node that runs its child when a predicate of a two-actor value holds.
struct ConditionalNode {
    void CombatBehaviorTreeConditionalNode_Enter(CombatBehaviorContext* context);

    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    bool (*predicate)(float value);
    float (*value)(Actor* attacker, Actor* target);
    CombatBehaviorTree::CombatBehaviorAttacker attacker;
    CombatBehaviorTree::CombatBehaviorTarget target;
    uint8_t unk3A;
    uint8_t unk3B;
    uint32_t unk3C;
    bool failIsFinal;
};

inline uint32_t& NodeStatus(CombatBehaviorContext* context) {
    return *reinterpret_cast<uint32_t*>(reinterpret_cast<char*>(context) + 0x148);
}

// Runs the child when the predicate holds; otherwise finishes, marking failure when configured to.
void ConditionalNode::CombatBehaviorTreeConditionalNode_Enter(CombatBehaviorContext* context) {
    if (predicate(value(attacker.CombatBehaviorTree_CombatBehaviorAttacker_op_convert(), target.CombatBehaviorTree_CombatBehaviorTarget_op_convert()))) {
        CombatBehaviorThread_Descend(context, 0);
        return;
    }
    if (failIsFinal) {
        NodeStatus(context) = 1;
    }
    CombatBehaviorThread_Ascend(context);
}
}   // namespace f4m_1410f5f30

// @f4 0x1410f5fa0
// CombatBehaviorTreeCreateContextNode2<CombatBehaviorContextBlock,CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext,NiPointer<CombatInventoryItem> const & (__cdecl CombatBehav   combatbehaviortreenode.inl:389
namespace f4m_1410f5fb0 {
// Context block built on the context's stack buffer.  src: RTTI (CombatBehaviorContextBlock)
struct ContextBlock {
    void CombatBehaviorContextBlock_Enter();
};

struct StackRef;

// Growable byte stack holding context blocks.
struct StackBuffer {
    uint8_t* data;       // 0x00
    uint32_t capacity;   // 0x08
    uint32_t size;       // 0x0C

    void CombatBehaviorStack_CheckBuffer(uint32_t required);   // Reserve
    inline StackRef Allocate(uint32_t bytes);
};

// Reference into a stack buffer by offset.
struct StackRef {
    StackBuffer* buffer;   // 0x00
    uint32_t offset;       // 0x08

    StackRef() {}
    StackRef(StackBuffer* b, uint32_t o) : buffer(b), offset(o) {}
    void* Get() const { return buffer ? buffer->data + offset : 0; }
};

inline StackRef StackBuffer::Allocate(uint32_t bytes)
{
    uint32_t required = size + bytes;
    CombatBehaviorStack_CheckBuffer(required);
    uint32_t start = size;
    size = required;
    return StackRef(this, start);
}

struct CombatBehaviorExpression {
    void* function;   // 0x00
};

struct BehaviorTreeNode;

// Behavior tree execution context.
struct BehaviorTreeContext {
    StackBuffer stack;            // 0x000
    void* unk010;         // 0x010
    void* unk018;         // 0x018
    void* unk020;         // 0x020
    void* unk028;         // 0x028
    void* unk030;         // 0x030
    void* unk038;         // 0x038
    void* unk040;         // 0x040
    void* unk048;         // 0x048
    void* unk050;         // 0x050
    void* unk058;         // 0x058
    void* unk060;         // 0x060
    void* unk068;         // 0x068
    void* unk070;         // 0x070
    void* unk078;         // 0x078
    void* unk080;         // 0x080
    void* unk088;         // 0x088
    void* unk090;         // 0x090
    void* unk098;         // 0x098
    void* unk0A0;         // 0x0A0
    void* unk0A8;         // 0x0A8
    void* unk0B0;         // 0x0B0
    void* unk0B8;         // 0x0B8
    void* unk0C0;         // 0x0C0
    void* unk0C8;         // 0x0C8
    void* unk0D0;         // 0x0D0
    void* unk0D8;         // 0x0D8
    void* unk0E0;         // 0x0E0
    void* unk0E8;         // 0x0E8
    void* unk0F0;         // 0x0F0
    void* unk0F8;         // 0x0F8
    void* unk100;         // 0x100
    void* unk108;         // 0x108
    void* unk110;         // 0x110
    uint32_t frameCount;          // 0x118
    uint32_t unk11C;              // 0x11C
    void* unk120;                 // 0x120
    StackRef frame;               // 0x128
    BehaviorTreeNode* node;       // 0x138
    BehaviorTreeNode* unk140;     // 0x140
    uint32_t state;               // 0x148
    uint32_t unk14C;              // 0x14C

    StackRef CombatBehaviorStack_Allocate_5(const CombatBehaviorExpression& expression, const int32_t& value);
    void CombatBehaviorThread_Descend(uint32_t child);
};

// Behavior tree node creating a context block from an expression and a value.
struct CreateContextNode {
    const void* const* vtable;              // 0x00
    void* unk08;                            // 0x08
    void* unk10;                            // 0x10
    void* unk18;                            // 0x18
    void* unk20;                            // 0x20
    CombatBehaviorExpression expression;    // 0x28
    int32_t attackType;                     // 0x30

    void CombatBehaviorTreeCreateContextNode2_Enter(BehaviorTreeContext& context);
};

// Creates the node's context block, saves the current frame on the context stack and enters the block.
void CreateContextNode::CombatBehaviorTreeCreateContextNode2_Enter(BehaviorTreeContext& context)
{
    StackRef block = context.CombatBehaviorStack_Allocate_5(expression, attackType);
    StackRef slot = context.stack.Allocate(sizeof(StackRef));
    StackRef* saved = static_cast<StackRef*>(slot.Get());
    *saved = context.frame;
    BehaviorTreeNode* current = context.node;
    context.frame = StackRef(&context.stack, context.frameCount - 1);
    static_cast<ContextBlock*>(block.Get())->CombatBehaviorContextBlock_Enter();
    if (current == context.node && context.state != 1)
        context.CombatBehaviorThread_Descend(0);
}
}   // namespace f4m_1410f5fb0

// @f4 0x1410f6140
// CombatBehaviorTreeNodeObject<CombatBehaviorBash>::Enter   combatbehaviortreenode.inl:95
namespace f4m_1410f6150 {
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
class CombatBehaviorBash {
public:
    // The data it keeps on the behavior stack (4 bytes).  src: reasoned
    struct Context {
    };

    // CombatBehaviorBash::Enter  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorBash_Enter();
};

// A behavior tree node that runs a T.  src: RTTI
template <class T>
class CombatBehaviorTreeNodeObject {
public:
    void Enter(CombatBehaviorThread* thread);
};

// Pushes T's data and enters the current T.  src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeNodeObject<CombatBehaviorBash>::Enter(CombatBehaviorThread* thread)
{
    thread->stack.Allocate<CombatBehaviorBash::Context>();
    thread->GetObject<CombatBehaviorBash>()->CombatBehaviorBash_Enter();
}
}   // namespace f4m_1410f6150

// @f4 0x1410f6180
// CombatBehaviorTreeNodeObject<CombatBehaviorBlock>::Enter   combatbehaviortreenode.inl:95
namespace f4m_1410f6190 {
extern "C" void CombatBehaviorStack_CheckBuffer(void* self, uint32_t size);
extern "C" void CombatBehaviorBlock_Enter(void* self);

struct FUN_1408972d0_Struct
{
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10[0x22];
    uint32_t unk120;
};

extern "C" void CombatBehaviorTreeNodeObject_Enter(FUN_1408972d0_Struct* self, FUN_1408972d0_Struct* param_rdx)
{
    uint32_t newSize = param_rdx->unk0c + 0x18;
    CombatBehaviorStack_CheckBuffer(param_rdx, newSize);
    uint32_t oldSize = param_rdx->unk0c;
    param_rdx->unk0c = newSize;
    uint32_t* p = reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(param_rdx->unk00) + oldSize);
    if (p != nullptr)
    {
        p[0] = 0xff7fffff;
        p[1] = 0xff7fffff;
        p[2] = 0xff7fffff;
        p[3] = 0xff7fffff;
        p[4] = 0xff7fffff;
        p[5] = 0xff7fffff;
    }
    uint32_t offset = param_rdx->unk120;
    void* target = reinterpret_cast<void*>(reinterpret_cast<uint8_t*>(param_rdx->unk00) + offset);
    CombatBehaviorBlock_Enter(target);
}
}   // namespace f4m_1410f6190

// @f4 0x1410f61f0
// CombatBehaviorTreeNodeObject<CombatBehaviorBlockAttack>::Enter   combatbehaviortreenode.inl:95
namespace f4m_1410f6200 {
extern "C" void CombatBehaviorStack_CheckBuffer(void* self, uint32_t size);
extern "C" void CombatBehaviorBlockAttack_Enter(void* self);

struct Container_140897390 {
    uint8_t* data;
    uint32_t unk08;
    uint32_t size;
    uint8_t unk10[0x110];
    uint32_t unk120;
};

extern "C" void CombatBehaviorTreeNodeObject_Enter_2(void* unused_rcx, Container_140897390* self)
{
    uint32_t newSize = self->size + 0x10;
    CombatBehaviorStack_CheckBuffer(self, newSize);
    uint32_t oldSize = self->size;
    self->size = newSize;
    uint8_t* p = self->data + oldSize;
    if (p != nullptr) {
        *reinterpret_cast<uint32_t*>(p) = 0xff7fffff;
        *reinterpret_cast<uint32_t*>(p + 4) = 0xff7fffff;
        *reinterpret_cast<uint32_t*>(p + 8) = 0xff7fffff;
        *reinterpret_cast<uint32_t*>(p + 0xc) = 0xff7fffff;
    }
    uint32_t off = self->unk120;
    CombatBehaviorBlockAttack_Enter(self->data + off);
}
}   // namespace f4m_1410f6200

// @f4 0x1410f6250
// CombatBehaviorTreeNodeObject<CombatBehaviorBlockThreat>::Enter   combatbehaviortreenode.inl:95
namespace f4m_1410f6260 {
extern "C" void CombatBehaviorStack_CheckBuffer(void* self, uint32_t size);
extern "C" void CombatBehaviorBlockThreat_Enter(void* self);

struct Container_140897390 {
    uint8_t* data;
    uint32_t unk08;
    uint32_t size;
    uint8_t unk10[0x110];
    uint32_t unk120;
};

extern "C" void CombatBehaviorTreeNodeObject_Enter_3(void* unused_rcx, Container_140897390* self)
{
    uint32_t newSize = self->size + 0x10;
    CombatBehaviorStack_CheckBuffer(self, newSize);
    uint32_t oldSize = self->size;
    self->size = newSize;
    uint8_t* p = self->data + oldSize;
    if (p != nullptr) {
        *reinterpret_cast<uint32_t*>(p) = 0xff7fffff;
        *reinterpret_cast<uint32_t*>(p + 4) = 0xff7fffff;
        *reinterpret_cast<uint32_t*>(p + 8) = 0xff7fffff;
        *reinterpret_cast<uint32_t*>(p + 0xc) = 0xff7fffff;
    }
    uint32_t off = self->unk120;
    CombatBehaviorBlockThreat_Enter(self->data + off);
}
}   // namespace f4m_1410f6260

// @f4 0x1410f62b0
// CombatBehaviorTreeNodeObject<CombatBehaviorParry>::Enter   combatbehaviortreenode.inl:95
namespace f4m_1410f62c0 {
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
void CombatBehaviorParry_Enter(void* frame);                        // works on the current frame

// src: the function's name is not known. Grows the stack by a 4-byte element, then runs CombatBehaviorParry_Enter on the current
// frame.
void CombatBehaviorTreeNodeObject_Enter_4(void* owner, GrowStack4* stack)
{
    uint32_t size = stack->size + 4;
    CombatBehaviorStack_CheckBuffer(stack, size);
    stack->size = size;
    CombatBehaviorParry_Enter(stack->data + stack->frame);
}
}   // namespace f4m_1410f62c0

// @f4 0x1410f62f0
// CombatBehaviorTreeCreateContextNode<CombatBehaviorContextBlock>::EnterContext   combatbehaviortreenode.inl:332
namespace f4m_1410f6300 {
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

// The context CombatBehaviorContextBlock behaviors run in.  src: RTTI
class CombatBehaviorContextBlock {
public:
    // CombatBehaviorContextBlock::Enter(void)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorContextBlock_Enter();
    void Enter() { CombatBehaviorContextBlock_Enter(); }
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
void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextBlock>::EnterContext(CombatBehaviorThread* thread, CombatBehaviorStack::ObjectPtr object)
{
    thread->stack.Push(thread->context);
    CombatBehaviorStack::ObjectPtr newContext = { &thread->stack, thread->lastObjectOffset - 1 };
    thread->context = newContext;
    void* node = thread->activeNode;
    CombatBehaviorContextBlock* context = object.Get<CombatBehaviorContextBlock>();
    context->Enter();
    if (node == thread->activeNode) {
        context->Update();
        if (thread->state != 1) {
            thread->CombatBehaviorThread_Descend(0);
        }
    }
}
}   // namespace f4m_1410f6300

// @f4 0x1410f63b0
// CombatBehaviorTreeCreateContextNode<CombatBehaviorContextBlock>::Exit   combatbehaviortreenode.inl:297
namespace f4m_1410f63c0 {
// src: PC_PDB_2019 0x1410f63c0
// CombatBehaviorTreeCreateContextNode<CombatBehaviorContextBlock>::Exit(CombatBehaviorThread* apThread)

extern "C" void* BSTSingletonImplicit_QInstance();
extern "C" void CombatBehaviorContextMelee_dtor(void* apObject);

struct ObjectPtr {
    void* p0;
    void* p1;
};

struct CombatBehaviorStackLayout {
    char*    pBase;     // +0
    char     gap08[4];  // +8
    uint32_t uiPos;     // +0xC
};

struct CombatBehaviorThreadLayout {
    CombatBehaviorStackLayout Stack;   // +0  (16 bytes)
    char  gap10[0x128 - 0x10];
    ObjectPtr ContextPtr;              // +0x128
};

void CombatBehaviorTreeCreateContextNode_Exit(void* /*aThis*/, CombatBehaviorThreadLayout* apThread)
{
    CombatBehaviorStackLayout* stack = &apThread->Stack;

    uint32_t uiPos = stack->uiPos;
    uint32_t uiNewPos = uiPos - 0x10u;
    char* pEntry = stack->pBase + (uiPos - 0x10u);
    void* pFirst = *reinterpret_cast<void**>(pEntry);
    void* pSecond = *reinterpret_cast<void**>(pEntry + 8);
    stack->uiPos = uiNewPos;

    void* pMembers = BSTSingletonImplicit_QInstance();
    uint32_t uiCount = *reinterpret_cast<uint32_t*>(static_cast<char*>(pMembers) + 0x18);
    uint32_t uiObjectSize = ((uiCount + 3u) & ~3u) + 0x70u;

    uint32_t uiTargetPos = stack->uiPos - uiObjectSize;
    void* pObject = stack->pBase + uiTargetPos;
    CombatBehaviorContextMelee_dtor(pObject);

    uint32_t uiAlign = (uiObjectSize + 3u) & ~3u;
    stack->uiPos -= uiAlign;

    ObjectPtr ctx;
    ctx.p0 = pFirst;
    ctx.p1 = pSecond;
    apThread->ContextPtr = ctx;
}
}   // namespace f4m_1410f63c0

// @f4 0x1410f6430
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorBash>::Exit   combatbehaviortreenode.inl:25
namespace f4m_1410f6440 {
// Runtime data a combat behavior tree node hands to its child-count virtuals:
// the base of the child record buffer and the signed count they adjust.
struct CombatBehaviorNodeData
{
    void* recordBuffer;  // 0x00
    int   unk08;         // 0x08
    int   childCount;    // 0x0C
};

static_assert(offsetof(CombatBehaviorNodeData, childCount) == 0x0C, "");

// Stand-in for the behavior tree node object base; only the virtual slots
// around slot 3 are declared here.
class CombatBehaviorTreeNodeObjectBase
{
public:
    virtual void slot00();
    virtual void slot01();
    virtual void slot02();
    virtual void CombatBehaviorTreeNodeObjectBase_Exit(CombatBehaviorNodeData* nodeData);
};

// Virtual slot 3 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorBash>
// (src: RTTI): shrinks the child count of the given node data by 4.
void CombatBehaviorTreeNodeObjectBase::CombatBehaviorTreeNodeObjectBase_Exit(CombatBehaviorNodeData* nodeData)
{
    nodeData->childCount -= 4;
}
}   // namespace f4m_1410f6440

// @f4 0x1410f6440
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlock>::Exit   combatbehaviortreenode.inl:25
namespace f4m_1410f6450 {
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
class CombatBehaviorBlock {
public:
    // The data it keeps on the behavior stack (24 bytes).  src: reasoned
    struct Context {
        uint8_t pad00[0x18];
    };

    // CombatBehaviorBlock::Exit  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorBlock_Exit();
};

// The part of a behavior tree node that knows T.  src: RTTI
template <class T>
class CombatBehaviorTreeNodeObjectBase {
public:
    void Exit(CombatBehaviorThread* thread);
};

// Leaves the current T and pops its data.  src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlock>::Exit(CombatBehaviorThread* thread)
{
    thread->GetObject<CombatBehaviorBlock>()->CombatBehaviorBlock_Exit();
    CombatBehaviorStack& stack = thread->stack;
    const uint32_t popped = (sizeof(CombatBehaviorBlock::Context) + 3) & ~3u;
    CombatBehaviorBlock::Context* context = reinterpret_cast<CombatBehaviorBlock::Context*>(stack.buffer + (stack.size - popped));
    (void)context;
    stack.size -= popped;
}
}   // namespace f4m_1410f6450

// @f4 0x1410f6470
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlockAttack>::Exit   combatbehaviortreenode.inl:25
namespace f4m_1410f6480 {
struct Object
{
    uint64_t unknown000;
    uint8_t unknown008[0x4];
    uint32_t unknown00c;
    uint8_t unknown010[0x110];
    uint32_t unknown120;
};

void CombatBehaviorBlockAttack_Exit(uint64_t value);

void CombatBehaviorTreeNodeObjectBase_Exit_2(uint64_t context, Object* object)
{
    CombatBehaviorBlockAttack_Exit(object->unknown120 + object->unknown000);
    object->unknown00c -= 0x10;
}
}   // namespace f4m_1410f6480

// @f4 0x1410f64a0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlockThreat>::Exit   combatbehaviortreenode.inl:25
namespace f4m_1410f64b0 {
struct Object
{
    uint64_t unknown000;
    uint8_t unknown008[0x4];
    uint32_t unknown00c;
    uint8_t unknown010[0x110];
    uint32_t unknown120;
};

void CombatBehaviorBlockThreat_Exit(uint64_t value);

void CombatBehaviorTreeNodeObjectBase_Exit_3(uint64_t context, Object* object)
{
    CombatBehaviorBlockThreat_Exit(object->unknown120 + object->unknown000);
    object->unknown00c -= 0x10;
}
}   // namespace f4m_1410f64b0

// @f4 0x1410f64d0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorParry>::Exit   combatbehaviortreenode.inl:25
namespace f4m_1410f64e0 {
// src: RTTI: virtual function slot 3 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorParry>.
// Shrinks the signed child counter at +0x0C of the tree node it is given by 4.

class CbParryTreeNodeSlot3
{
public:
    virtual void slot00();
    virtual void slot01();
    virtual void slot02();
    virtual void CombatBehaviorTreeNodeObjectBase_Exit_4(void* node);
};

void CbParryTreeNodeSlot3::CombatBehaviorTreeNodeObjectBase_Exit_4(void* node)
{
    int* counter = static_cast<int*>(node);
    counter[3] += -4;
}
}   // namespace f4m_1410f64e0

// @f4 0x1410f64e0
// CombatBehaviorContext<CombatBehaviorContextMelee>::Fail   combatbehaviorcontext.inl:35
namespace f4m_1410f64f0 {
struct ScrapStackEntry_1410f64f0
{
    void* data;            // 00
    unsigned int offset;   // 08
    unsigned int pad0C;    // 0C
};

struct ScrapStackEntryArray_1410f64f0
{
    unsigned int capacity;        // 00, high bit set while the entries are stored locally
    unsigned int pad04;           // 04
    union
    {
        ScrapStackEntry_1410f64f0* heap;
        ScrapStackEntry_1410f64f0 local[16];
    } storage;                    // 08
    unsigned int size;            // 108

    ScrapStackEntry_1410f64f0* GetData() { return (capacity & 0x80000000) ? storage.local : storage.heap; }
    ScrapStackEntry_1410f64f0& operator[](unsigned int i) { return GetData()[i]; }
};

struct ScrapStack_1410f64f0
{
    char* base;                   // 000
    unsigned long long unk08;     // 008
    ScrapStackEntryArray_1410f64f0 entries; // 010
};

__declspec(thread) extern ScrapStack_1410f64f0* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_SetFailed(ScrapStack_1410f64f0* stack, bool flag);
void CombatBehaviorThread_Ascend(ScrapStack_1410f64f0* stack);
void CombatBehaviorThread_Abort(ScrapStack_1410f64f0* stack);

void CombatBehaviorContext_Fail(void* address)
{
    ScrapStack_1410f64f0* stack = CombatBehaviorController_pCurrentThread;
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
}   // namespace f4m_1410f64f0

// @f4 0x1410f65e0
// CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorFunc1<bool (__cdecl*)(float),CombatBehaviorExpression<CombatBehaviorFunc2<float (__cdecl*)(Actor *,Actor *),CombatBehaviorTree:   combatbehaviortreenode.h:231
namespace f4m_1410f65f0 {
extern int DAT_145ad8f88;
extern unsigned char DAT_145ad8f80[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type();

void* CombatBehaviorTreeConditionalNode_GetClassType()
{
    if ((DAT_145ad8f88 & 1) == 0)
    {
        DAT_145ad8f88 = DAT_145ad8f88 | 1;
        BSFixedString_ctor(DAT_145ad8f80, "CombatBehaviorTreeConditionalNode");
        atexit_f(GetClassType_2_destroy_type);
    }
    return DAT_145ad8f80;
}
}   // namespace f4m_1410f65f0

// @f4 0x1410f6640
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorBash>::GetClassType   combatbehaviortreenode.h:92
namespace f4m_1410f6650 {
extern int DAT_145ad8f48;
extern unsigned char DAT_145ad8f40[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_2();

void* CombatBehaviorTreeNodeObjectBase_GetClassType()
{
    if ((DAT_145ad8f48 & 1) == 0)
    {
        DAT_145ad8f48 = DAT_145ad8f48 | 1;
        BSFixedString_ctor(DAT_145ad8f40, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_2);
    }
    return DAT_145ad8f40;
}
}   // namespace f4m_1410f6650

// @f4 0x1410f66a0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlock>::GetClassType   combatbehaviortreenode.h:92
namespace f4m_1410f66b0 {
// Interned engine string (BSFixedString: one pointer into the string pool).
struct FixedString
{
    const char* data;
};

extern uint32_t DAT_145ad8f58;
extern FixedString DAT_145ad8f50;

void BSFixedString_ctor(FixedString* string, const char* text);
int atexit_f(void (*function)());
void GetClassType_2_destroy_type_3();

// The node type name, built on first use and released at exit.
const FixedString* CombatBehaviorTreeNodeObjectBase_GetClassType_2()
{
    if (!(DAT_145ad8f58 & 1))
    {
        DAT_145ad8f58 |= 1;
        BSFixedString_ctor(&DAT_145ad8f50, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_3);
    }
    return &DAT_145ad8f50;
}
}   // namespace f4m_1410f66b0

// @f4 0x1410f6700
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlockAttack>::GetClassType   combatbehaviortreenode.h:92
namespace f4m_1410f6710 {
extern int DAT_145ad8f38;
extern unsigned char DAT_145ad8f30[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_4();

void* CombatBehaviorTreeNodeObjectBase_GetClassType_3()
{
    if ((DAT_145ad8f38 & 1) == 0)
    {
        DAT_145ad8f38 = DAT_145ad8f38 | 1;
        BSFixedString_ctor(DAT_145ad8f30, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_4);
    }
    return DAT_145ad8f30;
}
}   // namespace f4m_1410f6710

// @f4 0x1410f6760
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlockThreat>::GetClassType   combatbehaviortreenode.h:92
namespace f4m_1410f6770 {
extern int DAT_145ad8f68;
extern unsigned char DAT_145ad8f60[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_5();

void* CombatBehaviorTreeNodeObjectBase_GetClassType_4()
{
    if ((DAT_145ad8f68 & 1) == 0)
    {
        DAT_145ad8f68 = DAT_145ad8f68 | 1;
        BSFixedString_ctor(DAT_145ad8f60, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_5);
    }
    return DAT_145ad8f60;
}
}   // namespace f4m_1410f6770

// @f4 0x1410f67c0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorParry>::GetClassType   combatbehaviortreenode.h:92
namespace f4m_1410f67d0 {
extern int DAT_145ad8f78;
extern unsigned char DAT_145ad8f70[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_6();

void* CombatBehaviorTreeNodeObjectBase_GetClassType_5()
{
    if ((DAT_145ad8f78 & 1) == 0)
    {
        DAT_145ad8f78 = DAT_145ad8f78 | 1;
        BSFixedString_ctor(DAT_145ad8f70, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_6);
    }
    return DAT_145ad8f70;
}
}   // namespace f4m_1410f67d0

// @f4 0x1410f6870
// CombatBehaviorContextChild<CombatBehaviorContextBlock,CombatBehaviorAction>::GetContext   combatbehaviorcontext.inl:16
namespace f4m_1410f6880 {
struct Element_1410f6880
{
    uint64_t pad;
    uint32_t offset;    // 0x08
    uint32_t pad2;
};

struct Table_1410f6880
{
    uint64_t base;          // 0x00
    uint64_t pad;
    uint32_t flags;         // 0x10: high bit = inline storage
    uint32_t pad2;
    union {
        Element_1410f6880* heap;
        Element_1410f6880 local[1];
    };                      // 0x18
};

struct ThreadCtx_1410f6880
{
    char pad[0x128];
    Table_1410f6880* table;     // 0x128
    uint64_t index;             // 0x130
};

extern __declspec(thread) ThreadCtx_1410f6880* CombatBehaviorController_pCurrentThread;

uint64_t CombatBehaviorContextChild_GetContext()
{
    ThreadCtx_1410f6880* ctx = CombatBehaviorController_pCurrentThread;
    Table_1410f6880* table = ctx->table;
    uint64_t index = ctx->index;
    Element_1410f6880* elements = (table->flags & 0x80000000) ? table->local : table->heap;
    return table->base + elements[(uint32_t)index].offset;
}
}   // namespace f4m_1410f6880

// @f4 0x1410f68c0
// CombatBehaviorContextChild<CombatBehaviorContextBlock,CombatBehaviorBranch>::GetContext   combatbehaviorcontext.inl:16
namespace f4m_1410f68d0 {
struct ScopedOffsetEntry
{
    void* owner;
    uint32_t offset;
};

struct ScopedOffsetTable
{
    char* base;
    uint64_t unk08;
    uint32_t sizeAndFlags;
    uint32_t unk14;
    ScopedOffsetEntry* entries;
};

struct ScopedOffsetContext
{
    char unk000[0x128];
    ScopedOffsetTable* table;
    uint64_t index;
};

extern __declspec(thread) ScopedOffsetContext* CombatBehaviorController_pCurrentThread;

// src: reasoned name (returns the current thread's entry address within its offset table)
char* GetThreadScopedEntryAddress_1410f68d0()
{
    ScopedOffsetContext* context = CombatBehaviorController_pCurrentThread;
    ScopedOffsetTable* table = context->table;
    uint64_t index = context->index;
    ScopedOffsetEntry* entries;
    if (table->sizeAndFlags & 0x80000000)
        entries = (ScopedOffsetEntry*)&table->entries;
    else
        entries = table->entries;
    return table->base + entries[(uint32_t)index].offset;
}
}   // namespace f4m_1410f68d0

// @f4 0x1410f6910
// CombatBehaviorStaticBlackboardBase<CombatBehaviorContextMelee,CombatBehaviorContextBase>::GetMemberSize   combatblackboard.inl:733
namespace f4m_1410f6920 {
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
}   // namespace f4m_1410f6920

// @f4 0x1410f6930
// CombatBehaviorContext<CombatBehaviorContextMelee>::GetObjectExtraSize   combatbehaviorcontext.inl:67
namespace f4m_1410f6940 {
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
}   // namespace f4m_1410f6940

// @f4 0x1410f6950
// CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorFunc1<bool (__cdecl*)(float),CombatBehaviorExpression<CombatBehaviorFunc2<float (__cdecl*)(Actor *,Actor *),CombatBehaviorTree:   combatbehaviortreenode.h:230
namespace f4m_1410f6960 {
extern int DAT_145ad8f88;
extern unsigned char DAT_145ad8f80[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type();

void* CombatBehaviorTreeConditionalNode_GetType()
{
    if ((DAT_145ad8f88 & 1) == 0)
    {
        DAT_145ad8f88 = DAT_145ad8f88 | 1;
        BSFixedString_ctor(DAT_145ad8f80, "CombatBehaviorTreeConditionalNode");
        atexit_f(GetClassType_2_destroy_type);
    }
    return DAT_145ad8f80;
}
}   // namespace f4m_1410f6960

// @f4 0x1410f69b0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorBash>::GetType   combatbehaviortreenode.h:91
namespace f4m_1410f69c0 {
class BSFixedString;
class CombatBehaviorBash;
template <class Behavior>
class CombatBehaviorTreeNodeObjectBase {
public:
    const BSFixedString& GetTypeName() const;
};

extern BSFixedString DAT_145ad8f40;
extern uint32_t DAT_145ad8f48;
extern void BSFixedString_ctor(BSFixedString* string, const char* value);
extern void GetClassType_2_destroy_type_2();
extern int atexit_f(void (*callback)());

// src: RTTI for CombatBehaviorTreeNodeObjectBase<CombatBehaviorBash>; string identifies the node type.
template <>
const BSFixedString& CombatBehaviorTreeNodeObjectBase<CombatBehaviorBash>::GetTypeName() const
{
    if (!(DAT_145ad8f48 & 1)) {
        DAT_145ad8f48 |= 1;
        BSFixedString_ctor(&DAT_145ad8f40, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_2);
    }
    return DAT_145ad8f40;
}
}   // namespace f4m_1410f69c0

// @f4 0x1410f6a10
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlock>::GetType   combatbehaviortreenode.h:91
namespace f4m_1410f6a20 {
extern int DAT_145ad8f58;
extern unsigned char DAT_145ad8f50[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_7();

void* CombatBehaviorTreeNodeObjectBase_GetType()
{
    if ((DAT_145ad8f58 & 1) == 0)
    {
        DAT_145ad8f58 = DAT_145ad8f58 | 1;
        BSFixedString_ctor(DAT_145ad8f50, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_7);
    }
    return DAT_145ad8f50;
}
}   // namespace f4m_1410f6a20

// @f4 0x1410f6a70
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlockAttack>::GetType   combatbehaviortreenode.h:91
namespace f4m_1410f6a80 {
extern int DAT_145ad8f38;
extern unsigned char DAT_145ad8f30[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_4();

void* CombatBehaviorTreeNodeObjectBase_GetType_2()
{
    if ((DAT_145ad8f38 & 1) == 0)
    {
        DAT_145ad8f38 = DAT_145ad8f38 | 1;
        BSFixedString_ctor(DAT_145ad8f30, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_4);
    }
    return DAT_145ad8f30;
}
}   // namespace f4m_1410f6a80

// @f4 0x1410f6ad0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlockThreat>::GetType   combatbehaviortreenode.h:91
namespace f4m_1410f6ae0 {
extern int DAT_145ad8f68;
extern unsigned char DAT_145ad8f60[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_5();

void* CombatBehaviorTreeNodeObjectBase_GetType_3()
{
    if ((DAT_145ad8f68 & 1) == 0)
    {
        DAT_145ad8f68 = DAT_145ad8f68 | 1;
        BSFixedString_ctor(DAT_145ad8f60, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_5);
    }
    return DAT_145ad8f60;
}
}   // namespace f4m_1410f6ae0

// @f4 0x1410f6b30
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorParry>::GetType   combatbehaviortreenode.h:91
namespace f4m_1410f6b40 {
extern int DAT_145ad8f78;
extern unsigned char DAT_145ad8f70[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_6();

void* CombatBehaviorTreeNodeObjectBase_GetType_4()
{
    if ((DAT_145ad8f78 & 1) == 0)
    {
        DAT_145ad8f78 = DAT_145ad8f78 | 1;
        BSFixedString_ctor(DAT_145ad8f70, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_6);
    }
    return DAT_145ad8f70;
}
}   // namespace f4m_1410f6b40

// @f4 0x1410f6b90
// CombatBehaviorTreeValueNodeT<unsigned int,CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextBlock,bool (__cdecl CombatBehaviorContextBlock::*)(void)const> > >::GetValue   combatbehaviortreenode.h:283
namespace f4m_1410f6ba0 {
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
class CombatBehaviorContextBlock {};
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
// src: PC_PDB_2019 0x1410f6ba0
template<>
unsigned int CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextBlock, bool (CombatBehaviorContextBlock::*)() const> > >::GetValue() const {
    return (CurrentBehaviorContext<CombatBehaviorContextBlock>()->*Value.Expression.Function)();
}
}   // namespace f4m_1410f6ba0

// @f4 0x1410f6cb0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorBash>::LoadGame   combatbehaviortreenode.inl:70
namespace f4m_1410f6cc0 {
void CombatBehaviorStack_CheckBuffer(void*, int);

void CombatBehaviorTreeNodeObjectBase_LoadGame(void* apArg1, void* apArg2)
{
    int offset = *(int*)((uintptr_t)apArg2 + 0xc);
    offset += 4;
    CombatBehaviorStack_CheckBuffer(apArg2, offset);
    *(int*)((uintptr_t)apArg2 + 0xc) = offset;
}
}   // namespace f4m_1410f6cc0

// @f4 0x1410f6ce0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlock>::LoadGame   combatbehaviortreenode.inl:70
namespace f4m_1410f6cf0 {
extern "C" void CombatBehaviorStack_CheckBuffer(void* self, uint32_t size);
extern "C" void AITimer_LoadGame(void* dst, void* src);

struct Cls_1408988d0 {
    uint8_t* data;
    uint32_t unk08;
    uint32_t size;
    uint8_t unk10[0x110];
    uint32_t offset120;
};

extern "C" void CombatBehaviorTreeNodeObjectBase_LoadGame_2(Cls_1408988d0* self, Cls_1408988d0* obj, void* src)
{
    uint32_t newSize = obj->size + 0x18;
    CombatBehaviorStack_CheckBuffer(obj, newSize);
    uint32_t oldSize = obj->size;
    obj->size = newSize;
    uint8_t* p = obj->data + oldSize;
    if (p != nullptr) {
        *reinterpret_cast<uint32_t*>(p + 0x00) = 0xff7fffff;
        *reinterpret_cast<uint32_t*>(p + 0x04) = 0xff7fffff;
        *reinterpret_cast<uint32_t*>(p + 0x08) = 0xff7fffff;
        *reinterpret_cast<uint32_t*>(p + 0x0c) = 0xff7fffff;
        *reinterpret_cast<uint32_t*>(p + 0x10) = 0xff7fffff;
        *reinterpret_cast<uint32_t*>(p + 0x14) = 0xff7fffff;
    }
    uint8_t* q = obj->data + obj->offset120;
    AITimer_LoadGame(q, src);
    AITimer_LoadGame(q + 8, src);
    AITimer_LoadGame(q + 0x10, src);
}
}   // namespace f4m_1410f6cf0

// @f4 0x1410f6d80
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlockAttack>::LoadGame   combatbehaviortreenode.inl:70
namespace f4m_1410f6d90 {
void CombatBehaviorStack_CheckBuffer(void* object, int value);
void AITimer_LoadGame(uint8_t* destination, void* source);

struct Element
{
    uint32_t unknown000;
    uint32_t unknown004;
    uint32_t unknown008;
    uint32_t unknown00c;
};

struct Object
{
    uint8_t* base;
    uint8_t unknown008[4];
    uint32_t unknown00c;
    uint8_t unknown010[0x110];
    uint32_t unknown120;
};

void CombatBehaviorTreeNodeObjectBase_LoadGame_3(void* context, Object* object, void* source)
{
    uint32_t nextOffset = object->unknown00c + 0x10;
    CombatBehaviorStack_CheckBuffer(object, nextOffset);
    uint32_t currentOffset = object->unknown00c;
    object->unknown00c = nextOffset;
    Element* element = (Element*)(object->base + currentOffset);
    if (element != nullptr)
    {
        element->unknown000 = 0xff7fffff;
        element->unknown004 = 0xff7fffff;
        element->unknown008 = 0xff7fffff;
        element->unknown00c = 0xff7fffff;
    }
    uint32_t finalOffset = object->unknown120;
    uint8_t* destination = object->base + finalOffset;
    AITimer_LoadGame(destination, source);
    AITimer_LoadGame(destination + 8, source);
}
}   // namespace f4m_1410f6d90

// @f4 0x1410f6e00
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlockThreat>::LoadGame   combatbehaviortreenode.inl:70
namespace f4m_1410f6e10 {
// src: PDB 1.10.155
struct AITimer
{
    float fStartTime;
    float fTargetTime;
};

// src: PDB 1.10.155
struct CombatBehaviorStack
{
    unsigned char* pBuffer;
    unsigned int uiBufferSize;
    unsigned int uiSize;
};

// src: PDB 1.10.155
struct CombatBehaviorThread
{
    CombatBehaviorStack Stack;
    unsigned char StackFrameArray[0x110];
    unsigned int uiStackPosition;
};

void CombatBehaviorStack_CheckBuffer(CombatBehaviorStack* stack, unsigned int newSize);
void AITimer_LoadGame(AITimer* timer, void* buffer);

// CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlockThreat>::LoadGame  // src: PDB 1.10.155
void CombatBehaviorTreeNodeObjectBase_LoadGame_4(void* aThis, CombatBehaviorThread* apThread, void* apLoadGameBuffer)
{
    unsigned int v5 = apThread->Stack.uiSize + 16;
    CombatBehaviorStack_CheckBuffer(&apThread->Stack, v5);
    unsigned int uiSize = apThread->Stack.uiSize;
    apThread->Stack.uiSize = v5;
    unsigned char* v7 = apThread->Stack.pBuffer + uiSize;
    if (v7 != nullptr)
    {
        AITimer* timers = (AITimer*)v7;
        timers[0].fStartTime = -FLT_MAX;
        timers[0].fTargetTime = -FLT_MAX;
        timers[1].fStartTime = -FLT_MAX;
        timers[1].fTargetTime = -FLT_MAX;
    }
    AITimer* v8 = (AITimer*)(apThread->Stack.pBuffer + apThread->uiStackPosition);
    AITimer_LoadGame(v8, apLoadGameBuffer);
    AITimer_LoadGame(v8 + 1, apLoadGameBuffer);
}
}   // namespace f4m_1410f6e10

// @f4 0x1410f6e80
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorParry>::LoadGame   combatbehaviortreenode.inl:70
namespace f4m_1410f6e90 {
void CombatBehaviorStack_CheckBuffer(void*, int);

void CombatBehaviorTreeNodeObjectBase_LoadGame_5(void* apArg1, void* apArg2)
{
    int offset = *(int*)((uintptr_t)apArg2 + 0xc);
    offset += 4;
    CombatBehaviorStack_CheckBuffer(apArg2, offset);
    *(int*)((uintptr_t)apArg2 + 0xc) = offset;
}
}   // namespace f4m_1410f6e90

// @f4 0x1410f6ec0
// BSTSingletonImplicit<CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextMelee,CombatBehaviorContextBase> > >::QInstance   bstsingleton.h:412
namespace f4m_1410f6ed0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct TransferStorage
{
    void* entries;
    uint32_t capacity;
};

struct TransferState
{
    uint32_t count;
};

struct TransferList
{
    TransferStorage storage;
    TransferState state;
};

extern volatile long DAT_145ad8f8c;
extern TransferList DAT_145ad8f90;
extern uint32_t DAT_145ad8fb0;

void BSTArrayHeapAllocator_ctor(TransferStorage* storage);
void BSTArrayBase_ctor(TransferState* state);
void QInstance_10_destroy_instance();
int atexit_f(void (*cleanup)());

struct InitializationWait
{
    uint32_t attempts;

    void Pause()
    {
        if (attempts < 10000)
        {
            ++attempts;
            Sleep(0);
        }
        else
        {
            Sleep(1);
        }
    }
};

TransferList* BSTSingletonImplicit_QInstance()
{
    long state = DAT_145ad8f8c;
    if (state != 2)
    {
        state = _InterlockedCompareExchange(&DAT_145ad8f8c, 1, 0);
        if (state == 1)
        {
            InitializationWait wait = { 0 };
            do
            {
                wait.Pause();
                state = DAT_145ad8f8c;
            } while (state == 1);
        }
    }

    if (!(DAT_145ad8fb0 & 1))
    {
        DAT_145ad8fb0 |= 1;
        BSTArrayHeapAllocator_ctor(&DAT_145ad8f90.storage);
        BSTArrayBase_ctor(&DAT_145ad8f90.state);
        atexit_f(QInstance_10_destroy_instance);
    }

    if (state == 0)
    {
        _mm_mfence();
        DAT_145ad8f8c = 2;
    }
    return &DAT_145ad8f90;
}
}   // namespace f4m_1410f6ed0

// @f4 0x1410f6f80
// CombatBehaviorTreeCreateContextNode<CombatBehaviorContextBlock>::SaveGame   combatbehaviortreenode.inl:357
namespace f4m_1410f6f90 {
struct Context;
struct Arg;

// A block with a base pointer and a stored offset at +0x120.  src: reasoned name
struct Blob {
    char* base;
    char unknown008[0x118];
    uint32_t offset;
};

void CombatBehaviorContextMelee_SaveGame(char* data, Arg* arg);

// Passes the data at the blob's stored offset on.
void CombatBehaviorTreeCreateContextNode_SaveGame(Context* context, Blob* blob, Arg* arg)
{
    CombatBehaviorContextMelee_SaveGame(blob->base + blob->offset, arg);
}
}   // namespace f4m_1410f6f90

// @f4 0x1410f6fa0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorBash>::SaveGame   combatbehaviortreenode.inl:59
namespace f4m_1410f6fb0 {
// Does nothing (an empty override or callback).
void CombatBehaviorTreeNodeObjectBase_SaveGame()
{
}
}   // namespace f4m_1410f6fb0

// @f4 0x1410f6fb0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlock>::SaveGame   combatbehaviortreenode.inl:59
namespace f4m_1410f6fc0 {
// src: RTTI (class key)
class BGSSaveGameBuffer {
};

// A save buffer for one form.  src: RTTI
class BGSSaveFormBuffer : public BGSSaveGameBuffer {
};

// src: RTTI (class key)
class BGSLoadGameBuffer;

// class key unknown (no RTTI)
class AITimer {
public:
    // AITimer::SaveGame  // src: modding community (Buffout 4 PDB)
    void AITimer_SaveGame(BGSSaveGameBuffer* buffer);

    uint8_t data[0x8];  // src: reasoned (the gap to the next field)
};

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
class CombatBehaviorBlock {
public:
    AITimer aiTimer00;
    AITimer aiTimer08;
    AITimer aiTimer10;
};

// The part of a behavior tree node that knows T.  src: RTTI
template <class T>
class CombatBehaviorTreeNodeObjectBase {
public:
    void SaveGame(CombatBehaviorThread* thread, BGSSaveFormBuffer* buffer);
};

// Saves the current CombatBehaviorBlock's state.  src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlock>::SaveGame(CombatBehaviorThread* thread, BGSSaveFormBuffer* buffer)
{
    CombatBehaviorBlock* object = thread->GetObject<CombatBehaviorBlock>();
    object->aiTimer00.AITimer_SaveGame(buffer);
    object->aiTimer08.AITimer_SaveGame(buffer);
    object->aiTimer10.AITimer_SaveGame(buffer);
}
}   // namespace f4m_1410f6fc0

// @f4 0x1410f7000
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlockAttack>::SaveGame   combatbehaviortreenode.inl:59
namespace f4m_1410f7010 {
void AITimer_SaveGame(void* apThis, void* apArg);

void CombatBehaviorTreeNodeObjectBase_SaveGame_2(void* apThis, char* apStack, void* apArg)
{
	char* pValue = *reinterpret_cast<char**>(apStack) + *reinterpret_cast<unsigned int*>(apStack + 0x120);
	AITimer_SaveGame(pValue, apArg);
	AITimer_SaveGame(pValue + 8, apArg);
}
}   // namespace f4m_1410f7010

// @f4 0x1410f7040
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlockThreat>::SaveGame   combatbehaviortreenode.inl:59
namespace f4m_1410f7050 {
void AITimer_SaveGame(void* apThis, void* apArg);

void CombatBehaviorTreeNodeObjectBase_SaveGame_3(void* apThis, char* apStack, void* apArg)
{
	char* pValue = *reinterpret_cast<char**>(apStack) + *reinterpret_cast<unsigned int*>(apStack + 0x120);
	AITimer_SaveGame(pValue, apArg);
	AITimer_SaveGame(pValue + 8, apArg);
}
}   // namespace f4m_1410f7050

// @f4 0x1410f7080
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorParry>::SaveGame   combatbehaviortreenode.inl:59
namespace f4m_1410f7090 {
// Does nothing (an empty override or callback).
void CombatBehaviorTreeNodeObjectBase_SaveGame_4()
{
}
}   // namespace f4m_1410f7090

// @f4 0x1410f7090
// CombatBehaviorContext<CombatBehaviorContextMelee>::Update   combatbehaviorcontext.h:55
namespace f4m_1410f70a0 {
// Does nothing (an empty override or callback).
void CombatBehaviorContext_Update()
{
}
}   // namespace f4m_1410f70a0

// @f4 0x1410f70a0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorBash>::Update   combatbehaviortreenode.inl:38
namespace f4m_1410f70b0 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread1410f70b0 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorBash_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode1410f70b0 {
    void CombatBehaviorTreeNodeObjectBase_Update(BehaviorThread1410f70b0* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode1410f70b0::CombatBehaviorTreeNodeObjectBase_Update(BehaviorThread1410f70b0* thread)
{
    CombatBehaviorBash_Update(thread->stack + thread->frameOffset);
}
}   // namespace f4m_1410f70b0

// @f4 0x1410f70b0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlock>::Update   combatbehaviortreenode.inl:38
namespace f4m_1410f70c0 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread1410f70c0 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorBlock_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode1410f70c0 {
    void CombatBehaviorTreeNodeObjectBase_Update_2(BehaviorThread1410f70c0* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode1410f70c0::CombatBehaviorTreeNodeObjectBase_Update_2(BehaviorThread1410f70c0* thread)
{
    CombatBehaviorBlock_Update(thread->stack + thread->frameOffset);
}
}   // namespace f4m_1410f70c0

// @f4 0x1410f70c0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlockAttack>::Update   combatbehaviortreenode.inl:38
namespace f4m_1410f70d0 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread1410f70d0 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorBlockAttack_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode1410f70d0 {
    void CombatBehaviorTreeNodeObjectBase_Update_3(BehaviorThread1410f70d0* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode1410f70d0::CombatBehaviorTreeNodeObjectBase_Update_3(BehaviorThread1410f70d0* thread)
{
    CombatBehaviorBlockAttack_Update(thread->stack + thread->frameOffset);
}
}   // namespace f4m_1410f70d0

// @f4 0x1410f70d0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlockThreat>::Update   combatbehaviortreenode.inl:38
namespace f4m_1410f70e0 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread1410f70e0 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorBlockThreat_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode1410f70e0 {
    void CombatBehaviorTreeNodeObjectBase_Update_4(BehaviorThread1410f70e0* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode1410f70e0::CombatBehaviorTreeNodeObjectBase_Update_4(BehaviorThread1410f70e0* thread)
{
    CombatBehaviorBlockThreat_Update(thread->stack + thread->frameOffset);
}
}   // namespace f4m_1410f70e0

// @f4 0x1410f70e0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorParry>::Update   combatbehaviortreenode.inl:38
namespace f4m_1410f70f0 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread1410f70f0 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorParry_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode1410f70f0 {
    void CombatBehaviorTreeNodeObjectBase_Update_5(BehaviorThread1410f70f0* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode1410f70f0::CombatBehaviorTreeNodeObjectBase_Update_5(BehaviorThread1410f70f0* thread)
{
    CombatBehaviorParry_Update(thread->stack + thread->frameOffset);
}
}   // namespace f4m_1410f70f0

// @f4 0x1410f70f0
// CombatBehaviorTreeCreateContextNode<CombatBehaviorContextBlock>::UpdateContext   combatbehaviortreenode.inl:271
namespace f4m_1410f7100 {
extern __declspec(thread) void* volatile CombatBehaviorController_pCurrentThread;
void CreateContextNode_Block_SyncThreadSlot() { CombatBehaviorController_pCurrentThread = CombatBehaviorController_pCurrentThread; }
}   // namespace f4m_1410f7100

// @f4 0x1410f7120
// CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorFunc1<bool (__cdecl*)(float),CombatBehaviorExpression<CombatBehaviorFunc2<float (__cdecl*)(Actor *,Actor *),CombatBehaviorTree:   combatbehaviortreenode.inl:231
namespace f4m_1410f7130 {
// CombatBehaviorTreeConditionalNode_Validate: true if the dword at 0x20 of arg2 equals 1.
// src: reasoned â€” cmp immediate + sete bool test on second arg (L34, Q4).
bool CombatBehaviorTreeConditionalNode_Validate(void* self, void* other) { return *(int*)((char*)other + 0x20) == 1; }
}   // namespace f4m_1410f7130

// @f4 0x1410f7130
// CombatBehaviorTreeCreateContextNode<CombatBehaviorContextBlock>::Validate   combatbehaviortreenode.inl:319
namespace f4m_1410f7140 {
// CombatBehaviorTreeCreateContextNode_Validate: true if the dword at 0x20 of arg2 equals 1.
// src: reasoned â€” cmp immediate + sete bool test on second arg (L34, Q4).
bool CombatBehaviorTreeCreateContextNode_Validate(void* self, void* other) { return *(int*)((char*)other + 0x20) == 1; }
}   // namespace f4m_1410f7140

// @f4 0x1410f7140
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorBash>::Validate   combatbehaviortreenode.h:89
namespace f4m_1410f7150 {
class CombatBehaviorBash;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorBash>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_Validate(CombatBehaviorTreeNodeObjectBase<CombatBehaviorBash>* node, CombatBehaviorThread* thread)
{
    return CombatBehaviorAction_Validate(thread);
}
}   // namespace f4m_1410f7150

// @f4 0x1410f7150
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlock>::Validate   combatbehaviortreenode.h:89
namespace f4m_1410f7160 {
class CombatBehaviorBlock;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorBranch_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 1

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlock>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 1.
bool CombatBehaviorTreeNodeObjectBase_Validate_2(CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlock>* node, CombatBehaviorThread* thread)
{
    return CombatBehaviorBranch_Validate(thread);
}
}   // namespace f4m_1410f7160

// @f4 0x1410f7160
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlockAttack>::Validate   combatbehaviortreenode.h:89
namespace f4m_1410f7170 {
class CombatBehaviorBlockAttack;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorBranch_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 1

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlockAttack>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 1.
bool CombatBehaviorTreeNodeObjectBase_Validate_3(CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlockAttack>* node, CombatBehaviorThread* thread)
{
    return CombatBehaviorBranch_Validate(thread);
}
}   // namespace f4m_1410f7170

// @f4 0x1410f7170
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlockThreat>::Validate   combatbehaviortreenode.h:89
namespace f4m_1410f7180 {
class CombatBehaviorBlockThreat;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlockThreat>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_Validate_4(CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlockThreat>* node, CombatBehaviorThread* thread)
{
    return CombatBehaviorAction_Validate(thread);
}
}   // namespace f4m_1410f7180

// @f4 0x1410f7180
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorParry>::Validate   combatbehaviortreenode.h:89
namespace f4m_1410f7190 {
class CombatBehaviorParry;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorParry>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_Validate_5(CombatBehaviorTreeNodeObjectBase<CombatBehaviorParry>* node, CombatBehaviorThread* thread)
{
    return CombatBehaviorAction_Validate(thread);
}
}   // namespace f4m_1410f7190

// @f4 0x142abcce0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142abccf0 {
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
}   // namespace f4m_142abccf0

// @f4 0x142abcd10
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142abcd20 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142abcd20

// @f4 0x142abcd20
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142abcd30 {
void atexit_f(void (*)());
void destroy_MaxKeyValue();

void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142abcd30

// @f4 0x142abcd30
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142abcd40 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_2();

void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142abcd40

// @f4 0x142abcd40
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142abcd50 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_3();

void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142abcd50

// @f4 0x142abcd50
// `dynamic initializer for 'BlockTree''   combatbehaviorblock.cpp:78
namespace f4m_142abcd60 {
// The global behavior tree object built here; only its vtable pointer is touched directly.  src: RTTI
struct CombatBehaviorTreeBlock {
    const void* const* vtable;
};

// the global tree instance
extern CombatBehaviorTreeBlock BlockTree_f;
// vtable of CombatBehaviorTreeBlock (src: RTTI)
extern const void* const DAT_142d69308[];

// CombatBehaviorTree base constructor (tree name).
void CombatBehaviorTree_ctor(void* tree, const char* name);
// destroys the global tree at exit
extern void destroy_BlockTree();
int atexit_f(void (*func)());

// src: RTTI + STRING "Block": dynamic initializer of the global CombatBehaviorTreeBlock
void InitCombatBehaviorTreeBlock()
{
    CombatBehaviorTree_ctor(&BlockTree_f, "Block");
    BlockTree_f.vtable = DAT_142d69308;
    atexit_f(destroy_BlockTree);
}
}   // namespace f4m_142abcd60

// @f4 0x142abcd90
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142abcda0 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_142abcda0

// @f4 0x142abcdb0
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142abcdc0 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142abcdc0

// @f4 0x142abcdd0
// `dynamic initializer for 'DEG_90''   bscoremath.h:52
namespace f4m_142abcde0 {
extern float DEG_1_f;
extern float DEG_90_f;

// Derives one global setting from another at startup.
void init_DEG_90()
{
    DEG_90_f = DEG_1_f * 90.0f;
}
}   // namespace f4m_142abcde0

// @f4 0x142abcdf0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142abce00 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142abce00

// @f4 0x142abce00
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142abce10 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142abce10

// @f4 0x142abce20
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142abce30 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142abce30

// @f4 0x142abce40
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142abce50 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142abce50

// @f4 0x142abce60
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142abce70 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142abce70

// @f4 0x142abce80
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142abce90 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145ad8f24;
extern float DAT_145ad8f28;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145ad8f24 = fBS2HkScaleSC_f;
	DAT_145ad8f28 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142abce90

// @f4 0x142abceb0
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142abcec0 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145ad8f14;
extern float DAT_145ad8f18;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145ad8f14 = fHk2BSScaleSC;
	DAT_145ad8f18 = fHk2BSScaleSC;
}
}   // namespace f4m_142abcec0

// @f4 0x142bebcd0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bebce0 {
// A handle-referenced object: the low 10 bits of refCount are the reference count; slot 1 deletes it.
struct HandleRefObject {
    virtual void Slot0();
    virtual void DeleteThis();
    long refCount;  // 08
};

// One entry of the global handle table.
struct HandleEntry {
    HandleRefObject* object;  // 00
    uint64_t data;            // 08
};

// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry DAT_1438cd038[0x200000];

// At exit: release every entry of the handle table, last to first.
void destroy_HandleEntries()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = DAT_1438cd038 + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}
}   // namespace f4m_142bebce0

// @f4 0x142bebd30
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bebd40 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bebd40

// @f4 0x142bebd40
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bebd50 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bebd50

// @f4 0x142bebd50
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bebd60 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bebd60

// @f4 0x142bebd60
// `dynamic atexit destructor for 'BlockTree''
namespace f4m_142bebd70 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BlockTree_f;
void CombatBehaviorTree_dtor(void *object);

void destroy_BlockTree_2() { CombatBehaviorTree_dtor(&BlockTree_f); }
}   // namespace f4m_142bebd70

// @f4 0x142bebd70
// `BSTSingletonImplicit<CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextMelee,CombatBehaviorContextBase> > >::QInstance'::`10'::`dynamic atexit destructor for '
namespace f4m_142bebd80 {
// A global array: the heap block, then the count.  src: modding community (BSTArray layout)
struct GlobalArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

extern GlobalArray DAT_145ad8f90;
void BSTArray_DestructItems(GlobalArray* array, uint32_t first, uint32_t count);
// The array halves' destructors.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Exit: destroys the elements, frees the block and tears the array down.
void QInstance_10_destroy_instance()
{
    if (DAT_145ad8f90.heap.data) {
        BSTArray_DestructItems(&DAT_145ad8f90, 0, DAT_145ad8f90.base.size);
        DAT_145ad8f90.heap.Deallocate();
        DAT_145ad8f90.base.size = 0;
    }
    BSTArrayBase_dtor(&DAT_145ad8f90.base);
    BSTArrayHeapAllocator_dtor(&DAT_145ad8f90.heap);
}
}   // namespace f4m_142bebd80

// @f4 0x142bebdd0
// `CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorFunc1<bool (__cdecl*)(float),CombatBehaviorExpression<CombatBehaviorFunc2<float (__cdecl*)(Actor *,Actor *),CombatBehaviorTree
namespace f4m_142bebde0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad8f80;
void BSFixedString_dtor(void *object);

void GetClassType_2_destroy_type() { BSFixedString_dtor(&DAT_145ad8f80); }
}   // namespace f4m_142bebde0

// @f4 0x142bebde0
// `CombatBehaviorTreeNodeObjectBase<CombatBehaviorBash>::GetClassType'::`2'::`dynamic atexit destructor for 'type''
namespace f4m_142bebdf0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad8f40;
void BSFixedString_dtor(void *object);

void GetClassType_2_destroy_type_2() { BSFixedString_dtor(&DAT_145ad8f40); }
}   // namespace f4m_142bebdf0

// @f4 0x142bebdf0
// `CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlock>::GetClassType'::`2'::`dynamic atexit destructor for 'type''
namespace f4m_142bebe00 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad8f50;
void BSFixedString_dtor(void *object);

void GetClassType_2_destroy_type_7() { BSFixedString_dtor(&DAT_145ad8f50); }
}   // namespace f4m_142bebe00

// @f4 0x142bebe00
// `CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlockAttack>::GetClassType'::`2'::`dynamic atexit destructor for 'type''
namespace f4m_142bebe10 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad8f30;
void BSFixedString_dtor(void *object);

void GetClassType_2_destroy_type_4() { BSFixedString_dtor(&DAT_145ad8f30); }
}   // namespace f4m_142bebe10

// @f4 0x142bebe10
// `CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlockThreat>::GetClassType'::`2'::`dynamic atexit destructor for 'type''
namespace f4m_142bebe20 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad8f60;
void BSFixedString_dtor(void *object);

void GetClassType_2_destroy_type_5() { BSFixedString_dtor(&DAT_145ad8f60); }
}   // namespace f4m_142bebe20

// @f4 0x142bebe20
// `CombatBehaviorTreeNodeObjectBase<CombatBehaviorParry>::GetClassType'::`2'::`dynamic atexit destructor for 'type''
namespace f4m_142bebe30 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad8f70;
void BSFixedString_dtor(void *object);

void GetClassType_2_destroy_type_6() { BSFixedString_dtor(&DAT_145ad8f70); }
}   // namespace f4m_142bebe30
