#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include "NiRefObject.h"
#include "BSTArray.h"
#include "MemoryManager.h"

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

// @f4 0x142abffa0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142abffb0 {
extern char destroy_MaxKeyValue_4;
void atexit_f(void *object);

void init_MaxKeyValue_4() { atexit_f(&destroy_MaxKeyValue_4); }
}   // namespace f4m_142abffb0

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
