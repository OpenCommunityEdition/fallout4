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

// @f4 0x1410f7120
// CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorFunc1<bool (__cdecl*)(float),CombatBehaviorExpression<CombatBehaviorFunc2<float (__cdecl*)(Actor *,Actor *),CombatBehaviorTree:   combatbehaviortreenode.inl:231
namespace f4m_1410f7130 {
// CombatBehaviorTreeConditionalNode_Validate: true if the dword at 0x20 of arg2 equals 1.
// src: reasoned â€” cmp immediate + sete bool test on second arg (L34, Q4).
bool CombatBehaviorTreeConditionalNode_Validate(void* self, void* other) { return *(int*)((char*)other + 0x20) == 1; }
}   // namespace f4m_1410f7130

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

// @f4 0x142bebdd0
// `CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorFunc1<bool (__cdecl*)(float),CombatBehaviorExpression<CombatBehaviorFunc2<float (__cdecl*)(Actor *,Actor *),CombatBehaviorTree
namespace f4m_142bebde0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad8f80;
void BSFixedString_dtor(void *object);

void GetClassType_2_destroy_type() { BSFixedString_dtor(&DAT_145ad8f80); }
}   // namespace f4m_142bebde0
