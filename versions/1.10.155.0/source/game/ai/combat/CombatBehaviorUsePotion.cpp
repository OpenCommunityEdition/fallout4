#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include "NiRefObject.h"
#include "BSTArray.h"
#include "MemoryManager.h"

// @f4 0x1411d7130
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::<lambda_3763db3ea44bebb6b5a5ba80abe5d030>   bsmodeldb.h:365
namespace f4m_1411d7140 {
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
}   // namespace f4m_1411d7140

// @f4 0x1411d7150
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::operator()   bsmodeldb.h:365
namespace f4m_1411d7160 {
void BSTSmartPointerPrivate_IfHelperDummy();

typedef void (*BoolType)();

static inline BoolType ToBool(void* const* handle)
{
    return *handle == 0 ? 0 : &BSTSmartPointerPrivate_IfHelperDummy;
}

bool lambda_3763db3e_op_call(void*** self, void** other)
{
    if (ToBool(other) == ToBool(self[0])) {
        *self[1] = other;
    }
    return *self[1] == 0;
}
}   // namespace f4m_1411d7160

// @f4 0x1411d7190
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::<lambda_3917b636d00e7b1a4c4f23c1c804481b>   bsqueuedresourcecollection.h:216
namespace f4m_1411d71a0 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* lambda_3917b636_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_1411d71a0

// @f4 0x1411d71a0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1411d71b0 {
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
}   // namespace f4m_1411d71b0

// @f4 0x1411d71f0
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1411d7200 {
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
}   // namespace f4m_1411d7200

// @f4 0x1411d7240
// CombatBehaviorContextUsePotion::CombatBehaviorContextUsePotion   combatbehaviorusepotion.cpp:58
namespace f4m_1411d7250 {
extern "C" void CombatBehaviorContextMagic_ctor(void* self);
extern "C" void BGSObjectInstance_ctor(void* result, void* src);

struct Cls_1411d7250 {
    uint8_t unk00[0x20];
    void* ptr20;
};

struct Ref_1411d7250 {
    void** vtable;
    volatile long refCount;
};

extern "C" Cls_1411d7250* CombatBehaviorContextUsePotion_ctor(Cls_1411d7250* self, uint8_t* src)
{
    CombatBehaviorContextMagic_ctor(self);
    void* result[2];
    BGSObjectInstance_ctor(result, src + 0x10);
    Ref_1411d7250* ref = static_cast<Ref_1411d7250*>(result[1]);
    self->ptr20 = result[0];
    if (ref != nullptr) {
        if (_InterlockedDecrement(&ref->refCount) == 0) {
            void** vt = ref->vtable;
            typedef void (*Fn)(Ref_1411d7250*, int);
            reinterpret_cast<Fn>(vt[0])(ref, 1);
        }
    }
    return self;
}
}   // namespace f4m_1411d7250

// @f4 0x1411d73f0
// CombatBehaviorContextUsePotion::CheckUsePotion   combatbehaviorusepotion.cpp:65
namespace f4m_1411d7400 {
// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>, BSPointerHandle)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : uiBits(arHandle.uiBits) {}

    unsigned int uiBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle kHandle;
};

// A reference-counted object that can be reached through a handle (the low 10 bits of the count are references).
// src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject : public NiRefObject
{
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
};

// src: Gamebryo (NiPointer)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class HandleManager;
class Actor;

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    __declspec(noalias) static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer) throw();
};

// src: PC_PDB_2019 (Actor: its BSHandleRefObject at 0x20)
class Actor
{
public:
    bool IsStartingAction() throw();
    bool IsMovementAnimationDriven() const throw();
    void DecRefCount() { kHandleRefObject.DecRefCount(); }

    char cFormData[0x20];
    BSHandleRefObject kHandleRefObject;   // 0x20
};

extern const BSPointerHandle<Actor> BSUntypedPointerHandle_hNull;   // the invalid actor handle

// A combat actor given either directly or by its handle (the handle only when there is no pointer).
struct CombatTargetPtrProxy
{
    CombatTargetPtrProxy(Actor* apActor, BSPointerHandle<Actor> ahActor) : pActor(apActor), hActor(apActor ? BSUntypedPointerHandle_hNull : ahActor) {}

    Actor* pActor;
    BSPointerHandle<Actor> hActor;
};

// The actor of a proxy, held for the scope.
class CombatTargetPtr
{
public:
    explicit CombatTargetPtr(const CombatTargetPtrProxy& arProxy)
    {
        if (arProxy.hActor.kHandle.uiBits)
        {
            BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(arProxy.hActor, spActor);
            pActor = spActor;
        }
        else
            pActor = arProxy.pActor;
    }
    Actor* operator->() const { return pActor; }

    NiPointer<Actor> spActor;
    Actor* pActor;
};

// src: PC_PDB_2019 (CombatController: the attacker handle at 0x68, the cached attacker at 0x178)
class CombatController
{
public:
    CombatTargetPtrProxy GetAttacker() const { return CombatTargetPtrProxy(pCachedAttacker, hAttacker); }

    char cControllerData[0x68];
    BSPointerHandle<Actor> hAttacker;       // 0x68
    char cControllerData2[0x178 - 0x6c];
    Actor* pCachedAttacker;                 // 0x178
};

// src: PC_PDB_2019 (the behavior tree's current context; its controller at 0x68)
struct CombatBehaviorTreeContext
{
    char cData[0x68];
    CombatController* pController;          // 0x68
};

// src: PC_PDB_2019 (CombatBehaviorThread: the tree context at 0x158)
struct CombatBehaviorThread
{
    char cData[0x158];
    CombatBehaviorTreeContext* pContext;    // 0x158
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;   // the thread's current combat behavior thread

class AlchemyItem;

// src: PC_PDB_2019 (CombatBehaviorContextUsePotion, 40 bytes: pPotion at 0x20)
class CombatBehaviorContextUsePotion
{
public:
    bool CheckUsePotion() const;

    char cContextData[0x20];
    AlchemyItem* pPotion;   // 0x20
};

// Whether the actor can drink a potion now: not starting an action and not driven by its movement animation.
// src: PC_PDB_2019 0x1411d7400
bool CombatBehaviorContextUsePotion::CheckUsePotion() const
{
    CombatTargetPtr spattacker(CombatBehaviorController_pCurrentThread->pContext->pController->GetAttacker());
    return !spattacker->IsStartingAction() && !spattacker->IsMovementAnimationDriven();
}
}   // namespace f4m_1411d7400

// @f4 0x1411d74d0
// CombatBehaviorContextUsePotion::SaveGame   combatbehaviorusepotion.cpp:92
namespace f4m_1411d74e0 {
struct Object;

struct Object
{
	char pad00[0x20];
	unsigned __int64 u20;
};

void CombatBehaviorContextMagic_SaveGame();
void BGSSaveGameBuffer_SaveFormID(unsigned __int64, unsigned __int64, unsigned int);

void CombatBehaviorContextUsePotion_SaveGame(Object* apThis, unsigned __int64 auiArg1)
{
	CombatBehaviorContextMagic_SaveGame();
	BGSSaveGameBuffer_SaveFormID(auiArg1, apThis->u20, 0);
}
}   // namespace f4m_1411d74e0

// @f4 0x1411d7510
// CombatBehaviorContextUsePotion::LoadGame   combatbehaviorusepotion.cpp:101
namespace f4m_1411d7520 {
// The object whose +0x20 slot receives the cast form.  src: reasoned name
struct Owner {
    char pad00[0x20];
    void* item;          // +0x20
};

// RTTI descriptors for the cast.  src: RTTI
extern "C" char DAT_1436cec70[];   // AlchemyItem
extern "C" char DAT_1436cb140[];   // TESForm

extern "C" void CombatBehaviorContextMagic_LoadGame(Owner* self);
extern "C" void BGSLoadGameBuffer_LoadFormID(void* reader, uint32_t* id);
extern "C" void* TESForm_GetFormByNumericID(uint32_t id);
extern "C" void* RTDynamicCast(void* object, int32_t offset, void* sourceType, void* targetType, int32_t isReference);

// Reads the form id, resolves it and stores the alchemy item cast.
// src: RTTI
void CombatBehaviorContextUsePotion_LoadGame(Owner* self, void* reader)
{
    CombatBehaviorContextMagic_LoadGame(self);

    uint32_t id = 0;
    BGSLoadGameBuffer_LoadFormID(reader, &id);
    void* form = TESForm_GetFormByNumericID(id);
    void* item = RTDynamicCast(form, 0, DAT_1436cb140, DAT_1436cec70, 0);

    self->item = item;
}
}   // namespace f4m_1411d7520

// @f4 0x1411d7580
// CombatBehaviorUsePotion::Enter   combatbehaviorusepotion.cpp:112
namespace f4m_1411d7590 {
// One frame of a behaviour thread's stack: where the frame's context lives in the stack buffer.
struct CombatBehaviorStackFrame {
    void* node;
    uint32_t contextOffset;
};

// The stack of a behaviour thread: a byte buffer for the contexts and the frames, kept inline while they fit.
struct CombatBehaviorStack {
    char* buffer;
    uint64_t bufferSize;
    uint32_t frameCapacity;
    uint32_t frameCount;

    CombatBehaviorStackFrame* GetFrames()
    {
        return (frameCapacity & 0x80000000) ? reinterpret_cast<CombatBehaviorStackFrame*>(&frames) : frames;
    }

    CombatBehaviorStackFrame* frames;
};

struct CombatBehaviorThread {
    void SetFailed(bool failed);
    void Ascend();

    char unknown000[0x128];
    CombatBehaviorStack* stack;
    uint32_t frameIndex;

    void* GetContext()
    {
        return stack->buffer + stack->GetFrames()[frameIndex].contextOffset;
    }
};

// The thread the behaviour tree is running on this thread.
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

class CombatBehaviorContextUsePotion {
public:
    bool CheckUsePotion() const;
    bool UsePotion() const;
};

template <class Context>
class CombatBehaviorContextAction {
public:
    static Context* GetContext() { return static_cast<Context*>(CombatBehaviorController_pCurrentThread->GetContext()); }
};

class CombatBehaviorUsePotion : public CombatBehaviorContextAction<CombatBehaviorContextUsePotion> {
public:
    void Enter();
};

// src: PC_PDB_2019 0x1411d7590
void CombatBehaviorUsePotion::Enter()
{
    bool used = false;
    CombatBehaviorContextUsePotion* context = GetContext();
    if (context->CheckUsePotion() && context->UsePotion())
        used = true;
    CombatBehaviorThread* thread = CombatBehaviorController_pCurrentThread;
    thread->SetFailed(!used);
    thread->Ascend();
}
}   // namespace f4m_1411d7590

// @f4 0x1411d7640
// <lambda_b646cb83a99851c9a8cb7b6373d8e630>::operator()   aiprocess.h:1380
namespace f4m_1411d7650 {
struct Target;
void BSTArray_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_b646cb83_op_call(Target** slot)
{
    BSTArray_Add(*slot);
    return 1;
}
}   // namespace f4m_1411d7650

// @f4 0x1411d7670
// <lambda_47e16576a602a41890d9b121b4a947a1>::operator()   aiprocess.h:1395
namespace f4m_1411d7680 {
struct Target;
void BSTArray_Add_2(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_47e16576_op_call(Target** slot)
{
    BSTArray_Add_2(*slot);
    return 1;
}
}   // namespace f4m_1411d7680

// @f4 0x1411d7690
// CombatBehaviorTreeUsePotion::Initialize   combatbehaviorusepotion.cpp:35
namespace f4m_1411d76a0 {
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
void CombatBehaviorTreeNode_ctor(TreeNode*);
TreeBranch* CombatBehaviorTree_AddNode(TreeBranch*, const char*, TreeNode*);
TreeBranch* CombatBehaviorTree_TreeBuilder_op_convert(TreeBranch*, TreeBranch*);
TreeBranch* CombatBehaviorTree_TreeBuilder_op_at(TreeBranch*, TreeBranch*);
TreeNode* CombatBehaviorTree_TreeBuilder_GetNode(TreeBranch*);
void CombatBehaviorTreeNode_AddChild(TreeNode*, TreeNode*);
void CombatBehaviorTree_CreateTree(BehaviorTree*, TreeNode*);
FixedString* BSFixedString_ctor(FixedString*, const char*);
void BSFixedString_op_assign(FixedString*, const FixedString*);
void BSFixedString_dtor(FixedString*);
int FormatTextBuffer(char*, size_t, const char*, ...);

template<class T>
inline T* AllocateNode() {
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return static_cast<T*>(MemoryManager_Allocate(&DAT_1438cc980, sizeof(T), 0, false));
}


struct IdleNode : TreeNode { float duration; };
struct EquipContext;
struct InventoryItem;
struct ContextNode : TreeNode { const InventoryItem* (*item)(EquipContext*); };
const InventoryItem* CombatBehaviorEquipContext_QEquippedItem(EquipContext*);
extern float DAT_1437222b0;
extern const char DAT_142d0b948;
extern const char DAT_142d79888;
extern const char DAT_142d0ad98;
extern const char DAT_142d0acd8;
extern const char DAT_142d0ac18;
extern const char DAT_142d797c8;

void CombatBehaviorTreeUsePotion_Initialize(BehaviorTree* tree)
{
    float waitDuration = DAT_1437222b0;
    IdleNode* idle;
    if (IdleNode* storage = AllocateNode<IdleNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch = &DAT_142d0b948;
        storage->duration = 0.25f;
        idle = storage;
    } else {
        idle = 0;
    }
    IdleNode* wait;
    if (IdleNode* storage = AllocateNode<IdleNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch = &DAT_142d0b948;
        storage->duration = waitDuration;
        wait = storage;
    } else {
        wait = 0;
    }
    TreeNode* usePotion;
    if (TreeNode* storage = AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch = &DAT_142d79888;
        usePotion = storage;
    } else {
        usePotion = 0;
    }
    TreeNode* sequence;
    if (TreeNode* storage = AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch = &DAT_142d0ad98;
        sequence = storage;
    } else {
        sequence = 0;
    }
    TreeNode* selector;
    if (TreeNode* storage = AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch = &DAT_142d0acd8;
        selector = storage;
    } else {
        selector = 0;
    }
    TreeNode* repeat;
    if (TreeNode* storage = AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch = &DAT_142d0ac18;
        repeat = storage;
    } else {
        repeat = 0;
    }
    ContextNode* context;
    if (ContextNode* storage = AllocateNode<ContextNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch = &DAT_142d797c8;
        storage->item = CombatBehaviorEquipContext_QEquippedItem;
        context = storage;
    } else {
        context = 0;
    }
    TreeBranch idleBranch;
    TreeBranch* idleResult = CombatBehaviorTree_AddNode(&idleBranch, "Use Potion Idle", idle);
    TreeBranch waitBranch;
    TreeBranch* waitResult = CombatBehaviorTree_AddNode(&waitBranch, "Use Potion Wait", wait);
    TreeBranch usePotionBranch;
    TreeBranch* usePotionResult = CombatBehaviorTree_AddNode(&usePotionBranch, "Use Potion", usePotion);
    TreeBranch* children1 = CombatBehaviorTree_TreeBuilder_op_convert(usePotionResult, waitResult);
    TreeBranch sequenceBranch;
    TreeBranch* sequenceResult = CombatBehaviorTree_AddNode(&sequenceBranch, "Use Potion Sequence", sequence);
    TreeBranch* subtree2 = CombatBehaviorTree_TreeBuilder_op_at(sequenceResult, children1);
    TreeBranch* children3 = CombatBehaviorTree_TreeBuilder_op_convert(subtree2, idleResult);
    TreeBranch selectorBranch;
    TreeBranch* selectorResult = CombatBehaviorTree_AddNode(&selectorBranch, "Use Potion Selector", selector);
    TreeBranch* subtree4 = CombatBehaviorTree_TreeBuilder_op_at(selectorResult, children3);
    TreeBranch repeatBranch;
    TreeBranch* repeatResult = CombatBehaviorTree_AddNode(&repeatBranch, "Use Potion Repeat", repeat);
    TreeBranch* subtree5 = CombatBehaviorTree_TreeBuilder_op_at(repeatResult, subtree4);
    TreeBranch contextBranch;
    TreeBranch* contextResult = CombatBehaviorTree_AddNode(&contextBranch, "Use Potion Context", context);
    TreeBranch* subtree6 = CombatBehaviorTree_TreeBuilder_op_at(contextResult, subtree5);
    TreeNode* root = CombatBehaviorTree_TreeBuilder_GetNode(subtree6);
    CombatBehaviorTree_CreateTree(tree, root);
    contextBranch.Release();
    repeatBranch.Release();
    selectorBranch.Release();
    sequenceBranch.Release();
    usePotionBranch.Release();
    waitBranch.Release();
    idleBranch.Release();
}
}   // namespace f4m_1411d76a0

// @f4 0x1411d7b40
// <lambda_1069aeac1ba9fd1e1282fe037ac054ca>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1411d7b50 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_1069aeac_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1411d7b50

// @f4 0x1411d7bc0
// <lambda_d483b7876e7d6eceef2ec755c8a0b007>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1411d7bd0 {
struct Manager_1411d7bd0
{
    uint8_t unk000[0x200];
    uint8_t queue[1]; // 0x200
};

extern Manager_1411d7bd0* DAT_1438ccfd0;

void BSResource_Streamer_RescheduleEntry_3(void* queue, void* item, uint32_t id);

struct Visitor_1411d7bd0
{
    bool lambda_d483b787_op_call(void* const& item);

    uint32_t id; // 0x00
};

// Queues the item under this visitor's id, when there is one; always asks to continue.
bool Visitor_1411d7bd0::lambda_d483b787_op_call(void* const& item)
{
    if (item)
    {
        BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd0->queue, item, id);
    }
    return false;
}
}   // namespace f4m_1411d7bd0

// @f4 0x1411d7c40
// <lambda_853ffc55d9b293e51cb5aa8f6d105776>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1411d7c50 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_853ffc55_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1411d7c50

// @f4 0x1411d7cd0
// <lambda_76e146c175d1e4467a32ae7358128fc2>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1411d7ce0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_76e146c1_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1411d7ce0

// @f4 0x1411d7cf0
// <lambda_76e146c175d1e4467a32ae7358128fc2>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1411d7d00 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* owner, void* entry);

bool lambda_76e146c1(void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1411d7d00

// @f4 0x1411d7d40
// <lambda_e5d12aeb4dd38d5aef5b4ba04d833599>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1411d7d50 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_e5d12aeb_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1411d7d50

// @f4 0x1411d7d90
// <lambda_e5d12aeb4dd38d5aef5b4ba04d833599>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1411d7da0 {
struct FormRecord
{
    void* dispatch;
    uint32_t formId;
    volatile uint32_t stateFlags;
};

struct FormUpdates;
struct FormRegistry
{
    unsigned char registryState[0x100];

    FormUpdates* GetUpdates()
    {
        return reinterpret_cast<FormUpdates*>(this + 1);
    }
};
struct FormEvent
{
    FormRecord* form;
};

extern FormRegistry* DAT_1438ccfd0;
void BSResource_EntryDBBase_ForceLoadEntry_2(FormUpdates* updates, FormRecord* form);

inline void ProcessFormState(FormRecord* form, FormRegistry* registry)
{
    const uint32_t state = form->stateFlags & 0x70000000u;
    if (state == 0x10000000u || state == 0x20000000u)
    {
        BSResource_EntryDBBase_ForceLoadEntry_2(registry->GetUpdates(), form);
        (void)form->stateFlags;
    }
}

bool lambda_e5d12aeb(const FormEvent& event)
{
    ProcessFormState(event.form, DAT_1438ccfd0);
    return true;
}
}   // namespace f4m_1411d7da0

// @f4 0x1411d7e10
// <lambda_8fb0ef9db313a02aea1a987cfc83e870>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1411d7e20 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_8fb0ef9d_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1411d7e20

// @f4 0x1411d7e60
// <lambda_8fb0ef9db313a02aea1a987cfc83e870>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1411d7e70 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_8fb0ef9d(ManagedObject* const& object)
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
}   // namespace f4m_1411d7e70

// @f4 0x1411d7ee0
// <lambda_b2865dc813b14228feb882234b60ffd8>::operator()   aiprocess.h:1441
namespace f4m_1411d7ef0 {
struct EntryFilter1411d7ef0 { const uint8_t* acceptedType; void** receiver; };
void BSTArray_Add(void* receiver, const void* const* entry);

int lambda_b2865dc8_op_call(const EntryFilter1411d7ef0* self, const void* const* entry)
{
    const void* incoming = *entry;
    uint8_t expected = *self->acceptedType;
    uint8_t actual = static_cast<const uint8_t*>(incoming)[0x1a];
    if (actual == expected) {
        BSTArray_Add(*self->receiver, entry);
    }
    return 1;
}
}   // namespace f4m_1411d7ef0

// @f4 0x1411d7f20
// <lambda_a349c38f29ead373e1b3167aecc0ac79>::operator()   aiprocess.h:1453
namespace f4m_1411d7f30 {
void BSTArray_Add_2(void* apArg1);

int lambda_a349c38f_op_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_Add_2(apArg1);
    return 1;
}
}   // namespace f4m_1411d7f30

// @f4 0x1411d7f60
// <lambda_c27b6f7bc087d94c71fd06959ef27041>::operator()   aiprocess.h:1441
namespace f4m_1411d7f70 {
struct Form_1411d7f70
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Collector_1411d7f70
{
    void* unk00;
};

void BSTArray_Add_2(void* collector, Form_1411d7f70** form);

struct Functor_1411d7f70
{
    const uint8_t* formType;
    Collector_1411d7f70** collector;

    uint32_t operator()(Form_1411d7f70** form) const
    {
        if ((*form)->formType == *formType)
            BSTArray_Add_2((*collector)->unk00, form);
        return 1;
    }
};

uint32_t lambda_c27b6f7b_op_call(Functor_1411d7f70* self, Form_1411d7f70** form)
{
    return (*self)(form);
}
}   // namespace f4m_1411d7f70

// @f4 0x1411d8000
// CombatBehaviorStack::Allocate<CombatBehaviorContextUsePotion,CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext,NiPointer<CombatInventoryItem> const & (__cdecl CombatBehavior   combatbehaviorstack.inl:86
namespace f4m_1411d8010 {
// A reference-counted object released through its deleting destructor.
struct RefCounted1411d8010 {
    virtual ~RefCounted1411d8010();

    long refCount;
};

// A pointer together with the reference that keeps it alive.
struct Handle1411d8010 {
    void* pointer;
    RefCounted1411d8010* reference;

    ~Handle1411d8010()
    {
        RefCounted1411d8010* held = reference;
        if (held && _InterlockedDecrement(&held->refCount) == 0)
            delete held;
    }
};

Handle1411d8010 BGSObjectInstance_ctor(void* source);

// One slot of the per-thread table: an offset from the table base.
struct Slot1411d8010 {
    uint64_t unk00;
    uint32_t offset;
};

// A table of slots with inline storage when the top bit of the size is set.
struct SlotTable1411d8010 {
    char* base;
    uint64_t unk08;
    uint32_t sizeFlags;
    uint32_t unk14;
    union {
        Slot1411d8010* heap;
        Slot1411d8010 local[1];
    } slots;

    Slot1411d8010* Slots() { return (sizeFlags & 0x80000000) ? slots.local : slots.heap; }

    // The address the slot at index points to.
    void* SlotData(uint32_t index) { return base + Slots()[index].offset; }
};

// The per-thread context: the slot table and the current slot index.
struct ThreadContext1411d8010 {
    char pad000[0x128];
    SlotTable1411d8010* table;
    uint64_t index;
};

extern __declspec(thread) ThreadContext1411d8010* CombatBehaviorController_pCurrentThread;

// What the getter hands back: an object whose +0x10 member gives the handle.
struct Source1411d8010 {
    char pad00[0x10];
    char handleSource[8];
};

typedef Source1411d8010** (*Getter1411d8010)(void* slotData);

struct Header1411d8010 {
    uint32_t unk00;
    char pad04[0x18 - 4];
    uint32_t extraSize;
};

// A record written at the reserved place.
struct Record1411d8010 {
    char pad00[0x20];
    void* handlePointer;

    void CombatBehaviorContextMagic_ctor(Source1411d8010* source);
};

struct Buffer1411d8010;

// Where a reserved record lives: the buffer and the offset inside it.
struct Placement1411d8010 {
    Buffer1411d8010* buffer;
    uint32_t offset;
};

// A growable byte buffer: data, capacity and the used size.
struct Buffer1411d8010 {
    Header1411d8010* BSTSingletonImplicit_QInstance();
    void CombatBehaviorStack_CheckBuffer(uint32_t size);
    Placement1411d8010 CombatBehaviorStack_Allocate(Getter1411d8010* getter);

    char* data;
    uint32_t capacity;
    uint32_t used;
};

// Reserves room for a record (header plus extra bytes, 4-byte aligned) and fills it from the current thread's slot.
Placement1411d8010 Buffer1411d8010::CombatBehaviorStack_Allocate(Getter1411d8010* getter)
{
    uint32_t size = ((((BSTSingletonImplicit_QInstance()->extraSize + 3) & ~3u) + 0x28) & ~3u) + used;
    CombatBehaviorStack_CheckBuffer(size);
    Placement1411d8010 placement;
    uint32_t offset = used;
    placement.buffer = this;
    placement.offset = offset;
    used = size;
    Record1411d8010* record = (Record1411d8010*)(data + offset);
    if (record) {
        ThreadContext1411d8010* context = CombatBehaviorController_pCurrentThread;
        SlotTable1411d8010* table = context->table;
        uint64_t index = context->index;
        Source1411d8010* source = *(*getter)(table->SlotData((uint32_t)index));
        record->CombatBehaviorContextMagic_ctor(source);
        Handle1411d8010 handle = BGSObjectInstance_ctor(source->handleSource);
        record->handlePointer = handle.pointer;
    }
    return placement;
}
}   // namespace f4m_1411d8010

// @f4 0x1411d8110
// CombatBehaviorStack::Allocate<CombatBehaviorUsePotion>   combatbehaviorstack.inl:74
namespace f4m_1411d8120 {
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
Cursor* CombatBehaviorStack_Allocate_2(Buffer* buffer, Cursor* out)
{
    uint32_t newSize = buffer->size + 4;
    CombatBehaviorStack_CheckBuffer(buffer, newSize);
    uint32_t offset = buffer->size;
    out->buffer = buffer;
    out->offset = offset;
    buffer->size = newSize;
    return out;
}
}   // namespace f4m_1411d8120

// @f4 0x1411d8160
// CombatBehaviorTree::CreateContext<CombatBehaviorContextUsePotion,CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext,NiPointer<CombatInventoryItem> const & (__cdecl CombatBeha   combatbehaviortree.inl:195
namespace f4m_1411d8170 {
struct Node {
    void* vtable;
    uint8_t field_08[0x20];
    uint64_t field_28;
};

extern char DAT_1438cc980;
extern int DAT_1438cce00;
extern char DAT_142d797c8;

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
        node->vtable = &DAT_142d797c8;
        node->field_28 = *source;
        return node;
    }
    return 0;
}
}   // namespace f4m_1411d8170

// @f4 0x1411d81e0
// CombatBehaviorTree::CreateObject<CombatBehaviorUsePotion>   combatbehaviortree.inl:100
namespace f4m_1411d81f0 {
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

class CombatBehaviorUsePotion;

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

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorUsePotion>::Create();
}   // namespace f4m_1411d81f0

// @f4 0x1411d8250
// CombatBehaviorStack::Deallocate<CombatBehaviorContextUsePotion>   combatbehaviorstack.inl:138
namespace f4m_1411d8260 {
struct Buffer
{
    uint64_t data;
    uint8_t unknown008[4];
    uint32_t used;
};

struct AllocationInfo
{
    uint8_t unknown000[0x18];
    uint32_t blockSize;
};

const AllocationInfo* BSTSingletonImplicit_QInstance();

void CombatBehaviorContextMagic_dtor(uint64_t destination);

void CombatBehaviorStack_Deallocate(Buffer* object)
{
    const AllocationInfo* info = BSTSingletonImplicit_QInstance();
    uint32_t block = (info->blockSize + 3) & 0xfffffffc;
    block += 0x28;
    uint64_t destination = object->data + (object->used - block);
    CombatBehaviorContextMagic_dtor(destination);
    uint32_t shrink = (block + 3) & 0xfffffffc;
    object->used -= shrink;
}
}   // namespace f4m_1411d8260

// @f4 0x1411d8310
// CombatBehaviorStack::GetObjectSize<CombatBehaviorContextUsePotion>   combatbehaviorstack.h:97
namespace f4m_1411d8320 {
struct UnkStruct_141164350 {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
};

extern "C" UnkStruct_141164350* BSTSingletonImplicit_QInstance();

extern "C" uint32_t CombatBehaviorStack_GetObjectSize()
{
    UnkStruct_141164350* ptr = BSTSingletonImplicit_QInstance();
    uint32_t val = ptr->unk18;
    val += 3;
    val &= 0xfffffffc;
    val += 0x28;
    return val;
}
}   // namespace f4m_1411d8320

// @f4 0x1411d8330
// CombatBehaviorStackUtilities::GetObjectSize<CombatBehaviorContextUsePotion>   combatbehaviorstack.h:50
namespace f4m_1411d8340 {
struct UnkStruct_141164350 {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
};

extern "C" UnkStruct_141164350* BSTSingletonImplicit_QInstance();

extern "C" uint32_t CombatBehaviorStackUtilities_GetObjectSize()
{
    UnkStruct_141164350* ptr = BSTSingletonImplicit_QInstance();
    uint32_t val = ptr->unk18;
    val += 3;
    val &= 0xfffffffc;
    val += 0x28;
    return val;
}
}   // namespace f4m_1411d8340

// @f4 0x1411d8370
// CombatBehaviorTreeCreateContextNode1<CombatBehaviorContextUsePotion,CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext,NiPointer<CombatInventoryItem> const & (__cdecl CombatB   combatbehaviortreenode.h:351
namespace f4m_1411d8380 {
extern void* DAT_142d797c8[];
void CombatBehaviorTreeNode_ctor(void* apThis);

void** CombatBehaviorTreeCreateContextNode1_ctor(void** apThis, void* const* apFunc)
{
	CombatBehaviorTreeNode_ctor(apThis);
	*apThis = DAT_142d797c8;
	apThis[5] = *apFunc;
	return apThis;
}
}   // namespace f4m_1411d8380

// @f4 0x1411d83b0
// CombatBehaviorTreeCreateContextNode<CombatBehaviorContextUsePotion>::CombatBehaviorTreeCreateContextNode<CombatBehaviorContextUsePotion>
namespace f4m_1411d83c0 {
// The object under construction: its vtable pointer comes first.
struct ConstructedObject
{
    const void* vtable;  // 0x00
};

// Base constructor of the object.
void CombatBehaviorTreeNode_ctor(ConstructedObject* object);

extern const char DAT_142d79768;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* CombatBehaviorTreeCreateContextNode_ctor(ConstructedObject* object)
{
    CombatBehaviorTreeNode_ctor(object);
    object->vtable = &DAT_142d79768;
    return object;
}
}   // namespace f4m_1411d83c0

// @f4 0x1411d83e0
// CombatBehaviorTreeNodeObject<CombatBehaviorUsePotion>::CombatBehaviorTreeNodeObject<CombatBehaviorUsePotion>
namespace f4m_1411d83f0 {
struct DispatchObject1411d83f0 { const void* dispatch; };
extern const char DAT_142d79888[];
void CombatBehaviorTreeNode_ctor(DispatchObject1411d83f0* self);

DispatchObject1411d83f0* CombatBehaviorTreeNodeObject_ctor(DispatchObject1411d83f0* self)
{
    CombatBehaviorTreeNode_ctor(self);
    self->dispatch = DAT_142d79888;
    return self;
}
}   // namespace f4m_1411d83f0

// @f4 0x1411d8410
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorUsePotion>::CombatBehaviorTreeNodeObjectBase<CombatBehaviorUsePotion>
namespace f4m_1411d8420 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d79828[];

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
    vftable = DAT_142d79828;
    return this;
}
}   // namespace f4m_1411d8420

// @f4 0x1411d8440
// CombatBehaviorContextUsePotion::CombatBehaviorContextUsePotion   combatbehaviorusepotion.h:27
namespace f4m_1411d8450 {
void CombatBehaviorContextMagic_ctor_2(void* apThis);

void* CombatBehaviorContextUsePotion_ctor_2(void* apThis)
{
	CombatBehaviorContextMagic_ctor_2(apThis);
	return apThis;
}
}   // namespace f4m_1411d8450

// @f4 0x1411d8460
// CombatBehaviorTreeUsePotion::CombatBehaviorTreeUsePotion   combatbehaviorusepotion.cpp:29
namespace f4m_1411d8470 {
// The behavior tree object constructed here; only its vtable pointer is touched directly.  src: RTTI
struct CombatBehaviorTreeUsePotion {
    const void* const* vtable;
};

// vtable of CombatBehaviorTreeUsePotion (src: RTTI)
extern const void* const DAT_142d796c0[];

// CombatBehaviorTree base constructor (tree name).
void CombatBehaviorTree_ctor(void* tree, const char* name);

// src: RTTI + STRING "UsePotion": constructor of CombatBehaviorTreeUsePotion
CombatBehaviorTreeUsePotion* ConstructCombatBehaviorTreeUsePotion(CombatBehaviorTreeUsePotion* tree)
{
    CombatBehaviorTree_ctor(tree, "UsePotion");
    tree->vtable = DAT_142d796c0;
    return tree;
}
}   // namespace f4m_1411d8470

// @f4 0x1411d84f0
// CombatBehaviorTreeCreateContextNode1<CombatBehaviorContextUsePotion,CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext,NiPointer<CombatInventoryItem> const & (__cdecl CombatB
namespace f4m_1411d8500 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorContextUsePotion;

class CombatBehaviorEquipContext;

class CombatInventoryItem;

template <class T> class CombatBehaviorExpression;

template <class T0, class T1> class CombatBehaviorMemberFunc;

template <class T0, class T1> class CombatBehaviorTreeCreateContextNode1;

template <class T> class NiPointer;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeCreateContextNode1<CombatBehaviorContextUsePotion, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, const NiPointer<CombatInventoryItem>& (CombatBehaviorEquipContext::*)() const>>>* object);  // CombatBehaviorTreeCreateContextNode1<CombatBehaviorContextUsePotion, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, const NiPointer<CombatInventoryItem>& (CombatBehaviorEquipContext::*)() const>>>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeCreateContextNode1<CombatBehaviorContextUsePotion, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, const NiPointer<CombatInventoryItem>& (CombatBehaviorEquipContext::*)() const>>>'s vtable, .?AV?$CombatBehaviorTreeCreateContextNode1@VCombatBehaviorContextUsePotion@@V?$CombatBehaviorExpression@V?$CombatBehaviorMemberFunc@VCombatBehaviorEquipContext@@P81@EBAAEBV?$NiPointer@VCombatInventoryItem@@@@XZ@@@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeCreateContextNode1<CombatBehaviorContextUsePotion, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, const NiPointer<CombatInventoryItem>& (CombatBehaviorEquipContext::*)() const>>>* object, unsigned int flags)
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
}   // namespace f4m_1411d8500

// @f4 0x1411d8550
// CombatBehaviorTreeCreateContextNode<CombatBehaviorContextUsePotion>::`scalar deleting destructor'
namespace f4m_1411d8560 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

struct CombatBehaviorTreeNode
{
    CombatBehaviorTreeNode* CombatBehaviorTreeCreateContextNode_scalar_deleting_destructor(uint32_t deleteFlags);
};

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNode* node);

CombatBehaviorTreeNode* CombatBehaviorTreeNode::CombatBehaviorTreeCreateContextNode_scalar_deleting_destructor(uint32_t deleteFlags)
{
    CombatBehaviorTreeNode_dtor(this);
    if (deleteFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1411d8560

// @f4 0x1411d85b0
// CombatBehaviorTreeNodeObject<CombatBehaviorUsePotion>::`scalar deleting destructor'
namespace f4m_1411d85c0 {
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
}   // namespace f4m_1411d85c0

// @f4 0x1411d8610
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorUsePotion>::`scalar deleting destructor'
namespace f4m_1411d8620 {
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
}   // namespace f4m_1411d8620

// @f4 0x1411d8670
// CombatBehaviorContextUsePotion::`scalar deleting destructor'
namespace f4m_1411d8680 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void CombatBehaviorContextMagic_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorContextUsePotion_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    CombatBehaviorContextMagic_dtor(apArg1, apArg2);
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
}   // namespace f4m_1411d8680

// @f4 0x1411d86d0
// CombatBehaviorTreeCreateContextNode<CombatBehaviorContextUsePotion>::Abort   combatbehaviortreenode.inl:287
namespace f4m_1411d86e0 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread1411d86e0 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorContext_Abort(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode1411d86e0 {
    void CombatBehaviorTreeCreateContextNode_Abort(BehaviorThread1411d86e0* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode1411d86e0::CombatBehaviorTreeCreateContextNode_Abort(BehaviorThread1411d86e0* thread)
{
    CombatBehaviorContext_Abort(thread->stack + thread->frameOffset);
}
}   // namespace f4m_1411d86e0

// @f4 0x1411d86e0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorUsePotion>::Abort   combatbehaviortreenode.inl:48
namespace f4m_1411d86f0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorUsePotion;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorUsePotion>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorUsePotion>* node)
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace f4m_1411d86f0

// @f4 0x1411d8710
// CombatBehaviorTreeCreateContextNode1<CombatBehaviorContextUsePotion,CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext,NiPointer<CombatInventoryItem> const & (__cdecl CombatB   combatbehaviortreenode.inl:379
namespace f4m_1411d8720 {
// The key of an entry: an index and its padding to eight bytes.  src: reasoned name
struct EntryKey {
    uint32_t index;  // 0x00
    uint32_t pad;    // 0x04
};

// A chain node: the owning object and its key.  src: reasoned name
struct ChainNode {
    void* owner;     // 0x00
    EntryKey key;    // 0x08
};

// The insertion slot returned by the lookup step.  src: reasoned name
struct Insertion {
    void* table;     // 0x00
    EntryKey key;    // 0x08
};

// The growable table that owns the chain.  src: reasoned name
struct ChainTable {
    void* data;                    // 0x000
    unsigned char unknown08[4];    // 0x008
    uint32_t size;                 // 0x00c
    unsigned char unknown10[0x108];// 0x010
    uint32_t field118;             // 0x118
    unsigned char unknown11c[0x0c];// 0x11c
    ChainNode node;                // 0x128
    unsigned char unknown138[0x10];// 0x138
    uint32_t field148;             // 0x148
};

extern "C" void CombatBehaviorStack_Allocate(ChainTable* table, Insertion* insertion, const void* key);
extern "C" void CombatBehaviorStack_CheckBuffer(ChainTable* table, uint32_t size);
extern "C" void CombatBehaviorThread_Descend(ChainTable* table, uint32_t value);

// Appends the table's current chain node to its storage and restarts the chain.
// src: reasoned name
void AppendChainNode(const void* key, ChainTable* table)
{
    Insertion insertion;
    CombatBehaviorStack_Allocate(table, &insertion, (const char*)key + 0x28);
    uint32_t newSize = table->size + 0x10;
    CombatBehaviorStack_CheckBuffer(table, newSize);
    uint32_t* pSize = &table->size;
    uint32_t oldSize = *pSize;
    *pSize = newSize;
    void** pp = &table->data;
    char* slot = (char*)*pp;
    ChainNode* out = (ChainNode*)(slot + oldSize);
    out->owner = table->node.owner;
    out->key = table->node.key;
    table->node.owner = table;
    insertion.key.index = table->field118 - 1;
    table->node.key = insertion.key;
    if (table->field148 != 1)
        CombatBehaviorThread_Descend(table, 0);
}
}   // namespace f4m_1411d8720

// @f4 0x1411d8890
// CombatBehaviorTreeCreateContextNode<CombatBehaviorContextUsePotion>::EnterContext   combatbehaviortreenode.inl:332
namespace f4m_1411d88a0 {
struct Index_1411d88a0
{
    Index_1411d88a0() {}
    explicit Index_1411d88a0(uint32_t v) : value(v) {}
    uint32_t value;
    uint32_t extra;
};

struct Frame_1411d88a0
{
    Frame_1411d88a0() {}
    Frame_1411d88a0(void* o, uint32_t i) : owner(o), index(i) {}
    void* owner;
    Index_1411d88a0 index;
};

struct Stack_1411d88a0
{
    char* data;                 // 0x00
    uint32_t capacity;          // 0x08
    uint32_t top;               // 0x0C

    void* Allocate(uint32_t size)
    {
        uint32_t newTop = top + size;
        CombatBehaviorStack_CheckBuffer(this, newTop);
        char* result = data + top;
        top = newTop;
        return result;
    }
    static void CombatBehaviorStack_CheckBuffer(Stack_1411d88a0* stack, uint32_t size);
};

struct Ctx_1411d88a0
{
    Stack_1411d88a0 stack;      // 0x000
    char pad10[0x118 - 0x10];
    uint32_t count;             // 0x118
    char pad11c[0x128 - 0x11c];
    Frame_1411d88a0 current;    // 0x128
    char pad138[0x148 - 0x138];
    int state;                  // 0x148
};

void CombatBehaviorThread_Descend(Ctx_1411d88a0* ctx, int arg);

void CombatBehaviorTreeCreateContextNode_EnterContext(void* node, Ctx_1411d88a0* ctx)
{
    Frame_1411d88a0* saved = (Frame_1411d88a0*)ctx->stack.Allocate(sizeof(Frame_1411d88a0));
    *saved = ctx->current;
    ctx->current = Frame_1411d88a0(ctx, ctx->count - 1);
    if (ctx->state != 1)
        CombatBehaviorThread_Descend(ctx, 0);
}
}   // namespace f4m_1411d88a0

// @f4 0x1411d8910
// CombatBehaviorTreeCreateContextNode<CombatBehaviorContextUsePotion>::Exit   combatbehaviortreenode.inl:297
namespace f4m_1411d8920 {
// The context a node replaces while it runs.
struct BehaviorContextRef
{
    void* context;
    void* owner;
};

// Type information of a behavior context.
struct BehaviorContextType
{
    uint8_t pad00[0x18];
    uint32_t size;  // 0x18
};

struct UsePotionContext;

BehaviorContextType* BSTSingletonImplicit_QInstance();
void CombatBehaviorContextMagic_dtor(UsePotionContext* context);

// Behavior tree execution stack: frames live at base + offset, growing upwards.
struct BehaviorTreeStack
{
    uint8_t* base;
    uint32_t unk08;
    volatile uint32_t top;  // 0x0c
    uint8_t pad10[0x118];
    BehaviorContextRef currentContext;  // 0x128

    // Removes the most recently pushed value of type T and returns it.
    template <class T>
    T Pop()
    {
        uint32_t offset = top;
        offset += (uint32_t)-(int32_t)sizeof(T);
        T* slot = (T*)(base + offset);
        T value = *slot;
        top = offset;
        return value;
    }

    // Drops size bytes (rounded up to four) from the top.
    void Discard(uint32_t size)
    {
        top -= (size + 3) & ~3u;
    }
};

// CombatBehaviorTreeCreateContextNode<CombatBehaviorContextUsePotion>.
struct CreateUsePotionContextNode
{
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void CombatBehaviorTreeCreateContextNode_Exit(BehaviorTreeStack* stack);
};

// Leaves the node: pops the saved context reference, destroys the context it created, and restores the saved one.
// Real name: CombatBehaviorTreeCreateContextNode<CombatBehaviorContextUsePotion>::Exit  // src: PDB 1.10.155
void CreateUsePotionContextNode::CombatBehaviorTreeCreateContextNode_Exit(BehaviorTreeStack* stack)
{
    BehaviorContextRef saved = stack->Pop<BehaviorContextRef>();
    uint32_t size = ((BSTSingletonImplicit_QInstance()->size + 3) & ~3u) + 0x28;
    CombatBehaviorContextMagic_dtor((UsePotionContext*)(stack->base + (stack->top - size)));
    stack->Discard(size);
    stack->currentContext = saved;
}
}   // namespace f4m_1411d8920

// @f4 0x1411d8990
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorUsePotion>::Exit   combatbehaviortreenode.inl:25
namespace f4m_1411d89a0 {
// CombatBehaviorUsePotion, virtual function slot 3 of its
// CombatBehaviorTreeNodeObjectBase part (RTTI): adjusts the child counter
// at +0x0C of the node it is given, by a fixed amount.
// src: RTTI

class CombatBehaviorTreeNodeObjectBase
{
public:
    virtual void CombatBehaviorTreeNodeObjectBase_Exit(void* node);
};

void CombatBehaviorTreeNodeObjectBase::CombatBehaviorTreeNodeObjectBase_Exit(void* node)
{
    int* counter = static_cast<int*>(node);
    counter[3] += -4;
}
}   // namespace f4m_1411d89a0

// @f4 0x1411d89a0
// CombatBehaviorContext<CombatBehaviorContextUsePotion>::GetClass   combatbehaviorcontext.inl:48
namespace f4m_1411d89b0 {
// src: reasoned layout from this function: a 16-byte table entry (an offset at +8)
struct OffsetTableEntry {
    uint64_t unk00;    // 00
    uint32_t offset;   // 08
    uint32_t unk0C;    // 0C
};

// src: reasoned layout from this function: the table (a base, flags with 0x80000000 = entries stored in place at
// +0x18, else a pointer to them there)
struct OffsetTable {
    uint8_t* base;              // 00
    uint64_t unk08;             // 08
    uint32_t flags;             // 10
    uint32_t unk14;             // 14
    OffsetTableEntry* entries;  // 18
};

// src: reasoned layout from this function: the owner (the table at +0x128, the index at +0x130)
struct OffsetTableOwner {
    uint8_t unk000[0x128];
    OffsetTable* table;   // 128
    uint64_t index;       // 130
};

// src: the function's name is not known. Returns the table's base plus the offset of the owner's entry.
uint8_t* CombatBehaviorContext_GetClass(OffsetTableOwner* owner)
{
    OffsetTable* table = owner->table;
    uint64_t index = owner->index;
    OffsetTableEntry* entries = (table->flags & 0x80000000) ? reinterpret_cast<OffsetTableEntry*>(&table->entries)
                                                            : table->entries;
    return table->base + entries[static_cast<uint32_t>(index)].offset;
}
}   // namespace f4m_1411d89b0

// @f4 0x1411d89d0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorUsePotion>::GetClassType   combatbehaviortreenode.h:92
namespace f4m_1411d89e0 {
extern int DAT_145ada4e8;
extern unsigned char DAT_145ada4e0[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type();

void* CombatBehaviorTreeNodeObjectBase_GetClassType()
{
    if ((DAT_145ada4e8 & 1) == 0)
    {
        DAT_145ada4e8 = DAT_145ada4e8 | 1;
        BSFixedString_ctor(DAT_145ada4e0, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type);
    }
    return DAT_145ada4e0;
}
}   // namespace f4m_1411d89e0

// @f4 0x1411d8ad0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorUsePotion>::GetType   combatbehaviortreenode.h:91
namespace f4m_1411d8ae0 {
extern int DAT_145ada4e8;
extern unsigned char DAT_145ada4e0[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type();

void* CombatBehaviorTreeNodeObjectBase_GetType()
{
    if ((DAT_145ada4e8 & 1) == 0)
    {
        DAT_145ada4e8 = DAT_145ada4e8 | 1;
        BSFixedString_ctor(DAT_145ada4e0, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type);
    }
    return DAT_145ada4e0;
}
}   // namespace f4m_1411d8ae0

// @f4 0x1411d8c30
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorUsePotion>::LoadGame   combatbehaviortreenode.inl:70
namespace f4m_1411d8c40 {
void CombatBehaviorStack_CheckBuffer(void*, int);

void CombatBehaviorTreeNodeObjectBase_LoadGame(void* apArg1, void* apArg2)
{
    int offset = *(int*)((uintptr_t)apArg2 + 0xc);
    offset += 4;
    CombatBehaviorStack_CheckBuffer(apArg2, offset);
    *(int*)((uintptr_t)apArg2 + 0xc) = offset;
}
}   // namespace f4m_1411d8c40

// @f4 0x1411d8c60
// CombatBehaviorTreeCreateContextNode<CombatBehaviorContextUsePotion>::SaveGame   combatbehaviortreenode.inl:357
namespace f4m_1411d8c70 {
extern "C" void CombatBehaviorContextMagic_SaveGame(void* self, void* arg);
extern "C" void BGSSaveGameBuffer_SaveFormID(void* self, void* arg, uint32_t flags);

extern "C" void CombatBehaviorTreeCreateContextNode_SaveGame(void* self, void* param2, void* param3)
{
    uint8_t* obj = reinterpret_cast<uint8_t*>(param2);
    uint8_t* base = reinterpret_cast<uint8_t*>(*reinterpret_cast<uint64_t*>(obj)) + *reinterpret_cast<uint32_t*>(obj + 0x120);
    CombatBehaviorContextMagic_SaveGame(base, param3);
    void* field = *reinterpret_cast<void**>(base + 0x20);
    BGSSaveGameBuffer_SaveFormID(param3, field, 0);
}
}   // namespace f4m_1411d8c70

// @f4 0x1411d8ca0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorUsePotion>::SaveGame   combatbehaviortreenode.inl:59
namespace f4m_1411d8cb0 {
// Does nothing (an empty override or callback).
void CombatBehaviorTreeNodeObjectBase_SaveGame()
{
}
}   // namespace f4m_1411d8cb0

// @f4 0x1411d8cb0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorUsePotion>::Update   combatbehaviortreenode.inl:38
namespace f4m_1411d8cc0 {
struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running.
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

// Makes the current node's parent the running thread's current node.
void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);

// The node is finished, so the running behavior thread goes back to its parent.
void CombatBehaviorTreeNodeObjectBase_Update(void* node)
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace f4m_1411d8cc0

// @f4 0x1411d8ce0
// CombatBehaviorTreeCreateContextNode<CombatBehaviorContextUsePotion>::UpdateContext   combatbehaviortreenode.inl:271
namespace f4m_1411d8cf0 {
extern __declspec(thread) void* volatile CombatBehaviorController_pCurrentThread;
void CreateContextNode_UsePotion_SyncThreadSlot() { CombatBehaviorController_pCurrentThread = CombatBehaviorController_pCurrentThread; }
}   // namespace f4m_1411d8cf0

// @f4 0x1411d8d10
// CombatBehaviorTreeCreateContextNode<CombatBehaviorContextUsePotion>::Validate   combatbehaviortreenode.inl:319
namespace f4m_1411d8d20 {
bool CombatBehaviorTreeCreateContextNode_Validate(void *, const void *object) {
  const char *bytes = static_cast<const char *>(object);
  return *reinterpret_cast<const uint32_t *>(bytes + 0x20) == 1;
}
}   // namespace f4m_1411d8d20

// @f4 0x1411d8d20
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorUsePotion>::Validate   combatbehaviortreenode.h:89
namespace f4m_1411d8d30 {
class CombatBehaviorUsePotion;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorUsePotion>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_Validate(CombatBehaviorTreeNodeObjectBase<CombatBehaviorUsePotion>* node, CombatBehaviorThread* thread)
{
    return CombatBehaviorAction_Validate(thread);
}
}   // namespace f4m_1411d8d30

// @f4 0x142abff30
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142abff40 {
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
}   // namespace f4m_142abff40

// @f4 0x142abff60
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142abff70 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142abff70

// @f4 0x142abff70
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142abff80 {
void atexit_f(void (*)());
void destroy_MaxKeyValue();

void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142abff80

// @f4 0x142abff80
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142abff90 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_2();

void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142abff90

// @f4 0x142abff90
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBT   bsresourcestreamer.h:162
namespace f4m_142abffa0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_3();

void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142abffa0

// @f4 0x142abffa0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142abffb0 {
extern char destroy_MaxKeyValue_4;
void atexit_f(void *object);

void init_MaxKeyValue_4() { atexit_f(&destroy_MaxKeyValue_4); }
}   // namespace f4m_142abffb0

// @f4 0x142abffb0
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142abffc0 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_142abffc0

// @f4 0x142abffd0
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142abffe0 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142abffe0

// @f4 0x142abfff0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142ac0000 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142ac0000

// @f4 0x142ac0000
// `dynamic initializer for 'UsePotionTree''   combatbehaviorusepotion.cpp:53
namespace f4m_142ac0010 {
// The global behavior tree object built here; only its vtable pointer is touched directly.  src: RTTI
struct CombatBehaviorTreeUsePotion {
    const void* const* vtable;
};

// the global tree instance
extern CombatBehaviorTreeUsePotion UsePotionTree_f;
// vtable of CombatBehaviorTreeUsePotion (src: RTTI)
extern const void* const DAT_142d796c0[];

// CombatBehaviorTree base constructor (tree name).
void CombatBehaviorTree_ctor(void* tree, const char* name);
// destroys the global tree at exit
extern void destroy_UsePotionTree();
int atexit_f(void (*func)());

// src: RTTI + STRING "UsePotion": dynamic initializer of the global CombatBehaviorTreeUsePotion
void InitCombatBehaviorTreeUsePotion()
{
    CombatBehaviorTree_ctor(&UsePotionTree_f, "UsePotion");
    UsePotionTree_f.vtable = DAT_142d796c0;
    atexit_f(destroy_UsePotionTree);
}
}   // namespace f4m_142ac0010

// @f4 0x142ac0040
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142ac0050 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142ac0050

// @f4 0x142ac0060
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142ac0070 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142ac0070

// @f4 0x142ac0080
// AnimationSpeedInformationConstants::`dynamic initializer for 'fMaxDirectionAngleDifferenceToDetermineAlignedSC''   animationspeedinformation.h:148
namespace f4m_142ac0090 {
extern float DEG_15_f;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_f;

void AnimationSpeedInformationConstants_init_fMaxDirectionAngleDifferenceToDetermineAlignedSC()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_f = DEG_15_f;
}
}   // namespace f4m_142ac0090

// @f4 0x142ac00a0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142ac00b0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142ac00b0

// @f4 0x142ac00c0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142ac00d0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142ac00d0

// @f4 0x142ac00e0
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142ac00f0 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145ada4d4;
extern float DAT_145ada4d8;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145ada4d4 = fBS2HkScaleSC_f;
	DAT_145ada4d8 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142ac00f0

// @f4 0x142ac0110
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142ac0120 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145ada4c4;
extern float DAT_145ada4c8;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145ada4c4 = fHk2BSScaleSC;
	DAT_145ada4c8 = fHk2BSScaleSC;
}
}   // namespace f4m_142ac0120

// @f4 0x142bed6c0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bed6d0 {
extern char DAT_1458cd038;

// Stand-in for the refcounted objects the table holds (Q5 flagged until include/ has the class).
class Handle_142bed6d0 {
public:
    virtual void Slot0_142bed6d0();
    virtual void Slot1_142bed6d0();

    long m_count;   // +0x08
};

void destroy_HandleEntries()
{
    int i = 0x1fffff;
    char* end = &DAT_1458cd038;
    for (; i >= 0; i--) {
        end -= 0x10;
        Handle_142bed6d0* node = *(Handle_142bed6d0**)end;
        if (node) {
            long count = _InterlockedDecrement(&node->m_count);
            if ((count & 0x3ff) == 0) {
                node->Slot1_142bed6d0();
            }
        }
    }
}
}   // namespace f4m_142bed6d0

// @f4 0x142bed720
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bed730 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bed730

// @f4 0x142bed730
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bed740 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bed740

// @f4 0x142bed740
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimD
namespace f4m_142bed750 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bed750

// @f4 0x142bed750
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bed760 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142bed760

// @f4 0x142bed760
// `dynamic atexit destructor for 'UsePotionTree''
namespace f4m_142bed770 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char UsePotionTree_f;
void CombatBehaviorTree_dtor(void *object);

void destroy_UsePotionTree_2() { CombatBehaviorTree_dtor(&UsePotionTree_f); }
}   // namespace f4m_142bed770

// @f4 0x142bed770
// `CombatBehaviorTreeNodeObjectBase<CombatBehaviorUsePotion>::GetClassType'::`2'::`dynamic atexit destructor for 'type''
namespace f4m_142bed780 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ada4e0;
void BSFixedString_dtor(void *object);

void GetClassType_2_destroy_type() { BSFixedString_dtor(&DAT_145ada4e0); }
}   // namespace f4m_142bed780
