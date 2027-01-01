#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <new>
#include <string.h>
#include "BSFixedString.h"

// @f4 0x1408996e0
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::<lambda_3763db3ea44bebb6b5a5ba80abe5d030>   bsmodeldb.h:365
namespace f4m_1408996f0 {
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
}   // namespace f4m_1408996f0

// @f4 0x140899700
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::operator()   bsmodeldb.h:365
namespace f4m_140899710 {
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
}   // namespace f4m_140899710

// @f4 0x140899740
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::<lambda_3917b636d00e7b1a4c4f23c1c804481b>   bsqueuedresourcecollection.h:216
namespace f4m_140899750 {
// src: reasoned name. A 32-bit handle or value wrapper.
struct Handle32 {
    Handle32& lambda_3917b636_ctor(const Handle32& other);

    uint32_t value;  // 00
};

// Copies the other's value (one instance of the wrapper's assignment).
Handle32& Handle32::lambda_3917b636_ctor(const Handle32& other)
{
    value = other.value;
    return *this;
}
}   // namespace f4m_140899750

// @f4 0x140899750
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140899760 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1458cd0a0;  // the host singleton

void BSResource_Streamer_RescheduleEntry(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool lambda_3917b636_op_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_140899760

// @f4 0x1408997a0
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1408997b0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry1408997b0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager1408997b0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager1408997b0* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry(void* list, Entry1408997b0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_4b841932_op_call(void* context, Entry1408997b0** item)
{
    EntryManager1408997b0* manager = DAT_1458cd0a0;
    Entry1408997b0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_1408997b0

// @f4 0x1408997f0
// CombatBehaviorContextThrow::CombatBehaviorContextThrow   combatbehaviorrangedthrow.cpp:63
namespace f4m_140899800 {
struct Object;

struct Member8_Object
{
	char data[0x10];
};

struct Object
{
	unsigned __int64 u0;
	Member8_Object k8;
	unsigned int u18;
	unsigned int u1c;
};

void CombatStaticBlackboard_ctor();
void BGSObjectInstance_ctor(void*, unsigned int, unsigned int);

Object* CombatBehaviorContextThrow_ctor(Object* apThis)
{
	CombatStaticBlackboard_ctor();
	apThis->u0 = 0;
	BGSObjectInstance_ctor(&apThis->k8, 0, 0);
	apThis->u18 = 0xffffffff;
	apThis->u1c = 0xff7fffff;
	return apThis;
}
}   // namespace f4m_140899800

// @f4 0x140899cb0
// CombatBehaviorContextThrow::CheckShouldThrow   combatbehaviorrangedthrow.cpp:117
namespace f4m_140899cc0 {
// addr: 0x140899cc0
// src: reasoned from PC_PDB_2019 0x140899cc0 (CombatBehaviorContextThrow::CheckShouldThrow)

class Actor;

class CombatState140899cc0 {
public:
    float CombatState_GetUnreachableTargetDistance(Actor* target) const;
};

struct AITimeStamp140899cc0 {
    float fTime;
};

struct CombatController140899cc0 {
    char pad0[0x48];
    CombatState140899cc0* pState;
};

struct CombatBehaviorThread140899cc0 {
    char pad0[0x68];
    CombatController140899cc0* pController;
};

struct CombatBehaviorTls140899cc0 {
    char pad0[0x158];
    CombatBehaviorThread140899cc0* pThread;
};

extern __declspec(thread) CombatBehaviorTls140899cc0* CombatBehaviorController_pCurrentThread;
extern "C" float DAT_14371e4a0;
extern "C" float DAT_14371e488;
extern "C" float AITimer_fTimer;

static inline float GetElapsed140899cc0(AITimeStamp140899cc0 stamp) {
    return AITimer_fTimer - stamp.fTime;
}

struct CombatBehaviorContextThrow140899cc0 {
    void* spAimController;
    char Weapon[0x10];
    unsigned int EquipIndex;
    AITimeStamp140899cc0 fLastThrowTimeStamp;

    bool CombatBehaviorContextThrow_CheckShouldThrow();
};

bool CombatBehaviorContextThrow140899cc0::CombatBehaviorContextThrow_CheckShouldThrow() {
    CombatState140899cc0* pState = CombatBehaviorController_pCurrentThread->pThread->pController->pState;
    float delay;
    if (pState->CombatState_GetUnreachableTargetDistance(0) > 0.0f) {
        delay = DAT_14371e4a0;
    } else {
        delay = DAT_14371e488;
    }
    return GetElapsed140899cc0(fLastThrowTimeStamp) >= delay;
}
}   // namespace f4m_140899cc0

// @f4 0x140899f10
// CombatBehaviorContextThrow::SaveGame   combatbehaviorrangedthrow.cpp:163
namespace f4m_140899f20 {
struct Object;

struct Member8_Object
{
	char data[0x10];
};

struct Member18_Object
{
	char data[0x4];
};

struct Member1c_Object
{
	char data[0x8];
};

struct Object
{
	unsigned __int64 u0;
	Member8_Object k8;
	Member18_Object k18;
	Member1c_Object k1c;
};

void CombatStaticBlackboard_SaveGame();
void CombatObjectT_Save(unsigned __int64, unsigned __int64);
void BGSObjectInstance_SaveGame(void*, unsigned __int64);
void BGSEquipIndex_SaveGame(void*, unsigned __int64);
void AITimeStamp_SaveGame(void*, unsigned __int64);

void CombatBehaviorContextThrow_SaveGame(Object* apThis, unsigned __int64 auiArg1)
{
	CombatStaticBlackboard_SaveGame();
	CombatObjectT_Save(auiArg1, apThis->u0);
	BGSObjectInstance_SaveGame(&apThis->k8, auiArg1);
	BGSEquipIndex_SaveGame(&apThis->k18, auiArg1);
	AITimeStamp_SaveGame(&apThis->k1c, auiArg1);
}
}   // namespace f4m_140899f20

// @f4 0x140899f70
// CombatBehaviorContextThrow::LoadGame   combatbehaviorrangedthrow.cpp:175
namespace f4m_140899f80 {
// src: PC_PDB_2019 0x140899f80 (CombatBehaviorContextThrow::LoadGame, Game/AI/Combat/CombatBehaviorRangedThrow.cpp)

class BGSLoadGameBuffer;
class BGSSaveGameBuffer;

class BGSLoadFormBuffer
{
public:
    operator BGSLoadGameBuffer*() { return (BGSLoadGameBuffer*)this; }
};

void LoadFourByteField(unsigned int& field, BGSLoadGameBuffer* buffer);

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount()
    {
        long count = _InterlockedDecrement(&m_uiRefCount);
        if (count == 0)
            DeleteThis();
    }

    long m_uiRefCount;  // 08
};

template <class T>
class NiPointer
{
public:
    NiPointer& operator=(T* object)
    {
        T* old = m_pObject;
        if (old != object) {
            if (object)
                object->IncRefCount();
            m_pObject = object;
            if (old)
                old->DecRefCount();
        }
        return *this;
    }

    T* m_pObject;
};

class CombatObject : public NiRefObject
{
};

class CombatObjectSaveLoadManager;

template <class Base, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT
{
public:
    static Base* Load(LoadBuffer* buffer);
};

class CombatProjectileAimController : public CombatObject
{
};

class BGSObjectInstance
{
public:
    void LoadGame(BGSLoadFormBuffer* buffer);

    void* pObject;          // 00
    void* spInstanceData;   // 08
};

template <class T>
class BGSObjectInstanceT : public BGSObjectInstance
{
};

class TESObjectWEAP;

class BGSEquipIndex
{
public:
    void LoadGame(BGSLoadGameBuffer* buffer) { LoadFourByteField(uiIndex, buffer); }

    unsigned int uiIndex;
};

class AITimeStamp
{
public:
    void LoadGame(BGSLoadGameBuffer* buffer);

    float fTime;
};

class CombatBehaviorContextBase
{
};

template <class Context, class Base>
class CombatBehaviorStaticBlackboardBase : public Base
{
};

template <class T>
class CombatStaticBlackboard
{
public:
    void LoadGame(BGSLoadGameBuffer* buffer);
};

template <class Context>
class CombatBehaviorContext
    : public CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<Context, CombatBehaviorContextBase> >
{
};

class CombatBehaviorContextThrow : public CombatBehaviorContext<CombatBehaviorContextThrow>
{
public:
    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    NiPointer<CombatProjectileAimController> spAimController;  // 00
    BGSObjectInstanceT<TESObjectWEAP> Weapon;                   // 08
    BGSEquipIndex EquipIndex;                                   // 18
    AITimeStamp fLastThrowTimeStamp;                            // 1c
};

void CombatBehaviorContextThrow::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    CombatBehaviorContext<CombatBehaviorContextThrow>::LoadGame(*apLoadGameBuffer);
    spAimController = static_cast<CombatProjectileAimController*>(
        CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Load(*apLoadGameBuffer));
    Weapon.LoadGame(apLoadGameBuffer);
    EquipIndex.LoadGame(*apLoadGameBuffer);
    fLastThrowTimeStamp.LoadGame(*apLoadGameBuffer);
}
}   // namespace f4m_140899f80

// @f4 0x14089a300
// CombatBehaviorTreeThrow::Initialize   combatbehaviorrangedthrow.cpp:45
namespace f4m_14089a310 {
struct BehaviorTree;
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


class Actor;
class EquipContext;
struct InventoryItem;
struct Attacker {};
struct ChanceExpression { float (*evaluate)(const Actor*);  };
struct RandomExpression { bool (*test)(float); ChanceExpression input; };
struct RandomNode : TreeNode { RandomExpression chance; bool enabled; };
struct IdleNode : TreeNode { float duration; };
struct ContextNode : TreeNode { const InventoryItem* (*item)(EquipContext*); };
bool RandomBoolChance(float chance);
const InventoryItem* CombatBehaviorEquipContext_QEquippedItem(EquipContext*);
float CombatBehaviorContextThrow_CalcThrowChance(const Actor*);
extern const char DAT_142d0b948;
extern const char DAT_142d0e1f8;
extern const char DAT_142d0e258;
extern const char DAT_142d0acd8;
extern const char DAT_142d0ac18;
extern const char DAT_142d0e138;

void CombatBehaviorTreeThrow_Initialize(BehaviorTree* tree)
{
    IdleNode* idle;
    if (IdleNode* storage = AllocateNode<IdleNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch = &DAT_142d0b948;
        storage->duration = 0.5f;
        idle = storage;
    } else {
        idle = 0;
    }
    TreeNode* attack;
    if (TreeNode* storage = AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch = &DAT_142d0e1f8;
        attack = storage;
    } else {
        attack = 0;
    }
    ChanceExpression chance;
    chance.evaluate = CombatBehaviorContextThrow_CalcThrowChance;
    RandomExpression condition = { RandomBoolChance, chance };
    RandomNode* random;
    if (RandomNode* storage = AllocateNode<RandomNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch = &DAT_142d0e258;
        storage->chance = condition;
        storage->enabled = true;
        random = storage;
    } else {
        random = 0;
    }
    char label[260];
    FormatTextBuffer(label, sizeof(label), "RandomNode - %s", "Throw");
    FixedString labelText;
    BSFixedString_op_assign(&random->name, BSFixedString_ctor(&labelText, label));
    BSFixedString_dtor(&labelText);
    CombatBehaviorTreeNode_AddChild(random, attack);
    TreeBranch attackBranch;
    CombatBehaviorTree_AddNode(&attackBranch, "Throw", attack);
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
        storage->dispatch = &DAT_142d0e138;
        storage->item = CombatBehaviorEquipContext_QEquippedItem;
        context = storage;
    } else {
        context = 0;
    }
    TreeBranch idleBranch;
    TreeBranch* children = CombatBehaviorTree_TreeBuilder_op_convert(&attackBranch, CombatBehaviorTree_AddNode(&idleBranch, "Throw Idle", idle));
    TreeBranch selectorBranch;
    children = CombatBehaviorTree_TreeBuilder_op_at(CombatBehaviorTree_AddNode(&selectorBranch, "Throw Attack Selector", selector), children);
    TreeBranch repeatBranch;
    children = CombatBehaviorTree_TreeBuilder_op_at(CombatBehaviorTree_AddNode(&repeatBranch, "Throw Repeat", repeat), children);
    TreeBranch contextBranch;
    children = CombatBehaviorTree_TreeBuilder_op_at(CombatBehaviorTree_AddNode(&contextBranch, "Throw Context", context), children);
    CombatBehaviorTree_CreateTree(tree, CombatBehaviorTree_TreeBuilder_GetNode(children));
    contextBranch.Release();
    repeatBranch.Release();
    selectorBranch.Release();
    attackBranch.Release();
    idleBranch.Release();
}
}   // namespace f4m_14089a310

// @f4 0x14089a740
// <lambda_9de728880019e8cbb21e6333ea026a6b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14089a750 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1438ccfd8;  // the host singleton

void BSResource_Streamer_RescheduleEntry_2(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool lambda_9de72888_op_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd8->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_14089a750

// @f4 0x14089a7c0
// <lambda_d0bf513778d134ffb47aaecca791389b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14089a7d0 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1438ccfd0;  // the host singleton

void BSResource_Streamer_RescheduleEntry_3(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool lambda_d0bf5137_op_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_14089a7d0

// @f4 0x14089a850
// <lambda_f61823139c22005df2dc43a091fbf918>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14089a860 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_f6182313_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_14089a860

// @f4 0x14089a870
// <lambda_f61823139c22005df2dc43a091fbf918>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14089a880 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_f6182313(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_14089a880

// @f4 0x14089a8c0
// <lambda_8b042b5dc59ff86bba4a9d07d75bfb05>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14089a8d0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_8b042b5d_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_14089a8d0

// @f4 0x14089a910
// <lambda_8b042b5dc59ff86bba4a9d07d75bfb05>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14089a920 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_8b042b5d(ManagedObject* const& object)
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
}   // namespace f4m_14089a920

// @f4 0x14089aa10
// CombatBehaviorExpression<CombatBehaviorFunc1<bool (__cdecl*)(float),CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextThrow,float (__cdecl CombatBehaviorContextThrow::*)(void)cons   combatbehaviorexpression.h:63
namespace f4m_14089aa20 {
// The heap or in-place block of a small array.
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    void* GetBuffer() const { return bLocal ? (void*)&acLocal : pHeap; }

    uint32_t uiCapacity : 31;
    uint32_t bLocal : 1;
    union {
        void* pHeap;
        char acLocal[N];
    };
};

// The objects a combat behavior thread creates, packed into one buffer.
class CombatBehaviorStack {
public:
    struct ObjectEntry {
        uint64_t uiTypeData;
        uint32_t uiOffset;
    };

    // Names one object on a stack by its index.
    class ObjectPtr {
    public:
        template <class T>
        T* GetObject() const {
            const ObjectEntry* pEntries = static_cast<const ObjectEntry*>(pStack->kObjects.GetBuffer());
            return reinterpret_cast<T*>(pStack->pBuffer + pEntries[uiIndex].uiOffset);
        }

        CombatBehaviorStack* pStack;
        uint32_t uiIndex;
    };

    char* pBuffer;
    uint64_t uiBufferSize;
    BSTSmallArrayHeapAllocator<0x100> kObjects;
};

class CombatBehaviorThread {
public:
    uint8_t aUnknown[0x128];
    CombatBehaviorStack::ObjectPtr kCurrentObject;
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

class CombatBehaviorContextThrow {
public:
    float GetFloat() const;
};

// Calls a member function of the current thread's context object of type T.
template <class T, class F>
class CombatBehaviorMemberFunc {
public:
    F pFunction;
};

template <class E>
class CombatBehaviorExpression;

template <class T, class F>
class CombatBehaviorExpression<CombatBehaviorMemberFunc<T, F> > {
public:
    template <class R>
    operator R() const {
        CombatBehaviorThread* pThread = CombatBehaviorController_pCurrentThread;
        CombatBehaviorStack::ObjectPtr kObject = pThread->kCurrentObject;
        T* pContext = kObject.GetObject<T>();
        return (pContext->*kFunction.pFunction)();
    }

    CombatBehaviorMemberFunc<T, F> kFunction;
};

// Calls a function with the value of one expression.
template <class F, class A>
class CombatBehaviorFunc1 {
public:
    template <class R>
    operator R() const {
        return pFunction(kArgument);
    }

    F pFunction;
    A kArgument;
};

template <class F, class A>
class CombatBehaviorExpression<CombatBehaviorFunc1<F, A> > {
public:
    template <class R>
    operator R() const {
        return kFunction.pFunction(kFunction.kArgument);
    }

    CombatBehaviorFunc1<F, A> kFunction;
};

typedef CombatBehaviorMemberFunc<CombatBehaviorContextThrow, float (CombatBehaviorContextThrow::*)() const> ThrowFloatFunc;

typedef CombatBehaviorFunc1<bool (*)(float), CombatBehaviorExpression<ThrowFloatFunc> > Func1Type;

// src: PC_PDB_2019 0x14089aa20
template CombatBehaviorExpression<Func1Type>::operator bool() const;
}   // namespace f4m_14089aa20

// @f4 0x14089aa70
// CombatBehaviorFunc1<bool (__cdecl*)(float),CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextThrow,float (__cdecl CombatBehaviorContextThrow::*)(void)const> > >::operator<bool> bo   combatbehaviorexpression.h:99
namespace f4m_14089aa80 {
// The heap or in-place block of a small array.
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    void* GetBuffer() const { return bLocal ? (void*)&acLocal : pHeap; }

    uint32_t uiCapacity : 31;
    uint32_t bLocal : 1;
    union {
        void* pHeap;
        char acLocal[N];
    };
};

// The objects a combat behavior thread creates, packed into one buffer.
class CombatBehaviorStack {
public:
    struct ObjectEntry {
        uint64_t uiTypeData;
        uint32_t uiOffset;
    };

    // Names one object on a stack by its index.
    class ObjectPtr {
    public:
        template <class T>
        T* GetObject() const {
            const ObjectEntry* pEntries = static_cast<const ObjectEntry*>(pStack->kObjects.GetBuffer());
            return reinterpret_cast<T*>(pStack->pBuffer + pEntries[uiIndex].uiOffset);
        }

        CombatBehaviorStack* pStack;
        uint32_t uiIndex;
    };

    char* pBuffer;
    uint64_t uiBufferSize;
    BSTSmallArrayHeapAllocator<0x100> kObjects;
};

class CombatBehaviorThread {
public:
    uint8_t aUnknown[0x128];
    CombatBehaviorStack::ObjectPtr kCurrentObject;
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

class CombatBehaviorContextThrow {
public:
    float GetFloat() const;
};

// Calls a member function of the current thread's context object of type T.
template <class T, class F>
class CombatBehaviorMemberFunc {
public:
    F pFunction;
};

template <class E>
class CombatBehaviorExpression;

template <class T, class F>
class CombatBehaviorExpression<CombatBehaviorMemberFunc<T, F> > {
public:
    template <class R>
    operator R() const {
        CombatBehaviorThread* pThread = CombatBehaviorController_pCurrentThread;
        CombatBehaviorStack::ObjectPtr kObject = pThread->kCurrentObject;
        T* pContext = kObject.GetObject<T>();
        return (pContext->*kFunction.pFunction)();
    }

    CombatBehaviorMemberFunc<T, F> kFunction;
};

// Calls a function with the value of one expression.
template <class F, class A>
class CombatBehaviorFunc1 {
public:
    template <class R>
    operator R() const {
        return pFunction(kArgument);
    }

    F pFunction;
    A kArgument;
};

typedef CombatBehaviorMemberFunc<CombatBehaviorContextThrow, float (CombatBehaviorContextThrow::*)() const> ThrowFloatFunc;

// src: PC_PDB_2019 0x14089aa80
template CombatBehaviorFunc1<bool (*)(float), CombatBehaviorExpression<ThrowFloatFunc> >::operator bool() const;
}   // namespace f4m_14089aa80

// @f4 0x14089abe0
// CombatBehaviorStack::Allocate<CombatBehaviorContextThrow>   combatbehaviorstack.inl:74
namespace f4m_14089abf0 {
uint64_t BSTSingletonImplicit_QInstance();
uint64_t CombatBehaviorStack_CheckBuffer(uint64_t, uint32_t);
uint64_t CombatStaticBlackboard_ctor(uint64_t);
uint64_t BGSObjectInstance_ctor(uint64_t, uint32_t, uint32_t);

uint64_t CombatBehaviorStack_Allocate(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = BSTSingletonImplicit_QInstance();
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(callResult1 + 0x18);
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg1 + 0xc);
    CombatBehaviorStack_CheckBuffer(arg1, (((((value2 + 3) & 0xfffffffcu) + 0x20) & 0xfffffffcu) + value3));
    const uint32_t value5 = *reinterpret_cast<const uint32_t*>(arg1 + 0xc);
    *reinterpret_cast<uint32_t*>(arg1 + 0xc) = (((((value2 + 3) & 0xfffffffcu) + 0x20) & 0xfffffffcu) + value3);
    *reinterpret_cast<uint64_t*>(arg2) = arg1;
    *reinterpret_cast<uint32_t*>(arg2 + 0x8) = value5;
    const uint64_t value9 = *reinterpret_cast<const uint64_t*>(arg1);
    if ((static_cast<uint64_t>(value5) + value9) == 0) {
        return arg2;
    }
    CombatStaticBlackboard_ctor((static_cast<uint64_t>(value5) + value9));
    *reinterpret_cast<uint64_t*>((static_cast<uint64_t>(value5) + value9)) = 0;
    BGSObjectInstance_ctor((static_cast<uint64_t>(value5) + value9) + 0x8, 0, 0);
    *reinterpret_cast<uint32_t*>((static_cast<uint64_t>(value5) + value9) + 0x18) = 0xffffffffu;
    *reinterpret_cast<uint32_t*>((static_cast<uint64_t>(value5) + value9) + 0x1c) = 0xff7fffffu;
    return arg2;
}
}   // namespace f4m_14089abf0

// @f4 0x14089ac70
// CombatBehaviorStack::Allocate<CombatBehaviorContextThrow,CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext,NiPointer<CombatInventoryItem> const & (__cdecl CombatBehaviorEqui   combatbehaviorstack.inl:86
namespace f4m_14089ac80 {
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

    Ret CombatBehaviorStack_Allocate_2(Callback* cb);
};

Info* BSTSingletonImplicit_QInstance(Buffer* b) throw();
void CombatBehaviorStack_CheckBuffer(Buffer* b, uint32_t size) throw();
void CombatBehaviorContextThrow_ctor_2(void* p, void* val) throw();

static inline uint32_t Align4(uint32_t v)
{
    return (v + 3) & 0xfffffffc;
}

Ret Buffer::CombatBehaviorStack_Allocate_2(Callback* cb)
{
    Info* info = BSTSingletonImplicit_QInstance(this);
    uint32_t newUsed = Align4(Align4(info->size) + 0x20) + this->used;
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
        uint32_t idx = (uint32_t)td->index;
        Entry* entries = (table->flags & 0x80000000) ? (Entry*)&table->ptr : table->ptr;
        void* item = table->base + entries[idx].offset;
        void** res = cb->fn(item);
        CombatBehaviorContextThrow_ctor_2(ptr, *res);
    }
    return r;
}
}   // namespace f4m_14089ac80

// @f4 0x14089b260
// CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextThrow,CombatBehaviorContextBase> >::CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextThrow,   combatblackboard.inl:580
namespace f4m_14089b270 {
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

// src: reasoned name. An object whose data block at +0x20 is described by a layout.
struct LayoutData20 {
    char unk00[0x20];
    char block[1];  // 20
};

DataLayout* BSTSingletonImplicit_QInstance();  // the layout of the block

// src: reasoned name (one instance of a template). Clears the block and lets every field of the layout construct
// its part; returns the object.
LayoutData20* CombatStaticBlackboard_ctor(LayoutData20* object)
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
}   // namespace f4m_14089b270

// @f4 0x14089b300
// CombatBehaviorTreeThrow::CombatBehaviorTreeThrow   combatbehaviorrangedthrow.cpp:39
namespace f4m_14089b310 {
// The behavior tree object constructed here; only its vtable pointer is touched directly.  src: RTTI
struct CombatBehaviorTreeThrow {
    const void* const* vtable;
};

// vtable of CombatBehaviorTreeThrow (src: RTTI)
extern const void* const DAT_142d0e070[];

// CombatBehaviorTree base constructor (tree name).
void CombatBehaviorTree_ctor(void* tree, const char* name);

// src: RTTI + STRING "Throw": constructor of CombatBehaviorTreeThrow
CombatBehaviorTreeThrow* ConstructCombatBehaviorTreeThrow(CombatBehaviorTreeThrow* tree)
{
    CombatBehaviorTree_ctor(tree, "Throw");
    tree->vtable = DAT_142d0e070;
    return tree;
}
}   // namespace f4m_14089b310

// @f4 0x14089b7d0
// CombatBehaviorContext<CombatBehaviorContextThrow>::Abort   combatbehaviorcontext.inl:23
namespace f4m_14089b7e0 {
// Per-thread state with a pending mode and its parent's state.  src: reasoned name
struct ThreadState {
    char unknown000[0x148];
    int32_t mode;
    char unknown14c[4];
    uint32_t flags;
    char unknown154[0xc];
    ThreadState* parent;

    bool IsPending() const { return (flags >> 3) & 1; }
};

extern __declspec(thread) ThreadState* CombatBehaviorController_pCurrentThread;

// src: reasoned name
struct Worker {
    char unknown000[1];

    void CombatBehaviorContext_Abort();
    void CombatBehaviorContext_Fail();
};

// Drops the thread's pending mode unless its parent is in the same mode, then carries on.
void Worker::CombatBehaviorContext_Abort()
{
    ThreadState* state = CombatBehaviorController_pCurrentThread;
    if (state->mode == 2 && state->IsPending() && (!state->parent || state->parent->mode != 2)) {
        state->mode = 0;
        state->flags &= ~8u;
    }
    CombatBehaviorContext_Fail();
}
}   // namespace f4m_14089b7e0

// @f4 0x14089b8b0
// CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorFunc1<bool (__cdecl*)(float),CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextThrow,float (__cdecl Combat   combatbehaviortreenode.inl:214
namespace f4m_14089b8c0 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

struct RecordEntry
{
    uint64_t key;
    uint32_t offset;
    uint32_t size;
};

struct RecordStorage
{
    uint8_t* data;
    uint64_t dataSize;
    uint32_t flags;
    union
    {
        RecordEntry inlineEntries[1];
        RecordEntry* heapEntries;
    };

    RecordEntry* Entries()
    {
        return (flags & 0x80000000u) ? inlineEntries : heapEntries;
    }
};

struct RecordCursor
{
    uint8_t cursorData[0x128];
    RecordStorage* storage;
    uint32_t index;
};

extern __declspec(thread) RecordCursor* CombatBehaviorController_pCurrentThread;

struct TraversalState
{
    uint8_t traversalData[0x148];
    uint32_t skipChildren;
};

void CombatBehaviorThread_Ascend(TraversalState* traversal);
void CombatBehaviorThread_Descend(TraversalState* traversal, uint32_t childIndex);

struct TraversalVisitor
{
    uint8_t visitorData[0x28];
    bool (*ShouldVisitChild)();
    void (*VisitRecord)(void* record);
    bool skipChildren;

    void CombatBehaviorTreeConditionalNode_Enter(TraversalState* traversal);
};

// CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorFunc1<bool (__cdecl*)(float),CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBe in the 2019 PC symbols; placeholder name kept (template: CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorFunc1<bool (__cdecl*)(float),CombatBe)
void TraversalVisitor::CombatBehaviorTreeConditionalNode_Enter(TraversalState* traversal)
{
    RecordCursor* cursor = CombatBehaviorController_pCurrentThread;
    RecordStorage* storage = cursor->storage;
    VisitRecord(storage->data + storage->Entries()[cursor->index].offset);
    if (ShouldVisitChild())
        return CombatBehaviorThread_Descend(traversal, 0);

    if (skipChildren)
        traversal->skipChildren = 1;
    return CombatBehaviorThread_Ascend(traversal);
}
}   // namespace f4m_14089b8c0

// @f4 0x14089b9e0
// CombatBehaviorTreeCreateContextNode<CombatBehaviorContextThrow>::Enter   combatbehaviortreenode.inl:260
namespace f4m_14089b9f0 {
// addr: 0x14089b9f0
// src: PC_PDB_2019 0x14089b9f0
// src: public symbol name, PC_PDB_2019 0x14089b9f0
// CombatBehaviorTreeCreateContextNode<CombatBehaviorContextThrow>::Enter

class CombatBehaviorContextThrow_14089b9f0;
class CombatBehaviorStack_14089b9f0;
class CombatBehaviorThread_14089b9f0;

inline void* operator new(size_t, void* p) { return p; }
inline void operator delete(void*, void*) {}

struct CombatStaticBlackboardMemberArray_14089b9f0
{
    char pad00[0x18];
    unsigned int size;
};

struct BGSObjectInstance_14089b9f0
{
    void* object;
    void* instanceData;
};

// BSTSingletonImplicit<CombatStaticBlackboardMemberArray<...> >::QInstance
CombatStaticBlackboardMemberArray_14089b9f0& BSTSingletonImplicit_QInstance();
// CombatBehaviorStack::CheckBuffer
void CombatBehaviorStack_CheckBuffer(CombatBehaviorStack_14089b9f0* stack, unsigned int size);
// CombatStaticBlackboard<...>::CombatStaticBlackboard
void* CombatStaticBlackboard_ctor(CombatBehaviorContextThrow_14089b9f0* board);
// BGSObjectInstance::BGSObjectInstance
void* BGSObjectInstance_ctor(BGSObjectInstance_14089b9f0* instance, void* form, void* data);
// CombatBehaviorThread::Descend
void CombatBehaviorThread_Descend(CombatBehaviorThread_14089b9f0* thread, unsigned int child);

struct BGSObjectInstanceInit_14089b9f0 : public BGSObjectInstance_14089b9f0
{
    BGSObjectInstanceInit_14089b9f0(void* form, void* data) throw() { BGSObjectInstance_ctor(this, form, data); }
};

struct CombatStaticBlackboard_14089b9f0
{
    CombatStaticBlackboard_14089b9f0() throw() { CombatStaticBlackboard_ctor((CombatBehaviorContextThrow_14089b9f0*)this); }
};

class CombatBehaviorContextThrow_14089b9f0 : public CombatStaticBlackboard_14089b9f0
{
public:
    CombatBehaviorContextThrow_14089b9f0() throw() : target(0), weapon(0, 0), handle(0xffffffff), time(-3.402823466e+38F) {}
    void* target;
    BGSObjectInstanceInit_14089b9f0 weapon;
    unsigned int handle;
    float time;
};

class CombatBehaviorStack_14089b9f0
{
public:
    char* Allocate(unsigned int size)
    {
        unsigned int end = used + size;
        CombatBehaviorStack_CheckBuffer(this, end);
        unsigned int start = used;
        used = end;
        return buffer + start;
    }
    char* buffer;
    unsigned int capacity;
    unsigned int used;
};

struct CombatBehaviorContextIndex_14089b9f0
{
    CombatBehaviorContextIndex_14089b9f0(unsigned int v) : value(v) {}
    unsigned int value;
    unsigned int reserved;
};

struct CombatBehaviorContextFrame_14089b9f0
{
    CombatBehaviorContextFrame_14089b9f0(CombatBehaviorThread_14089b9f0* t, unsigned int i) : thread(t), index(i) {}
    CombatBehaviorThread_14089b9f0* thread;
    CombatBehaviorContextIndex_14089b9f0 index;
};

class CombatBehaviorThread_14089b9f0
{
public:
    CombatBehaviorStack_14089b9f0 stack;
    char pad10[0x108];
    unsigned int depth;
    char pad11c[0xc];
    CombatBehaviorContextFrame_14089b9f0 frame;
    char pad138[0x10];
    int state;
};

class CombatBehaviorTreeCreateContextNode_14089b9f0
{
public:
    void CombatBehaviorTreeCreateContextNode_Enter(CombatBehaviorThread_14089b9f0* apThread) const;
};

// Pushes a fresh throw context and the previous context frame onto the thread stack, then descends.
void CombatBehaviorTreeCreateContextNode_14089b9f0::CombatBehaviorTreeCreateContextNode_Enter(CombatBehaviorThread_14089b9f0* apThread) const
{
    unsigned int size = (BSTSingletonImplicit_QInstance().size + 3) & ~3;
    size = (size + sizeof(CombatBehaviorContextThrow_14089b9f0)) & ~3;
    new (apThread->stack.Allocate(size)) CombatBehaviorContextThrow_14089b9f0;
    CombatBehaviorContextFrame_14089b9f0* saved = (CombatBehaviorContextFrame_14089b9f0*)apThread->stack.Allocate(sizeof(CombatBehaviorContextFrame_14089b9f0));
    saved->thread = apThread->frame.thread;
    saved->index = apThread->frame.index;
    apThread->frame = CombatBehaviorContextFrame_14089b9f0(apThread, apThread->depth - 1);
    if (apThread->state != 1)
        CombatBehaviorThread_Descend(apThread, 0);
}
}   // namespace f4m_14089b9f0

// @f4 0x14089bc10
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorThrow>::Exit   combatbehaviortreenode.inl:25
namespace f4m_14089bc20 {
extern unsigned tls_index;  // _tls_index // src: PDB 1.10.155

// src: PDB 1.10.155
struct CombatTimerEntry
{
    unsigned pad0;
    unsigned pad4;
    unsigned offset;
    unsigned padC;
};

// src: PDB 1.10.155
union EntryStorage
{
    CombatTimerEntry* external;
    CombatTimerEntry inlineEntries[1];
};

// src: PDB 1.10.155
struct CombatTimerArray
{
    void* base;
    char pad8[8];
    unsigned flags;
    char pad14[4];
    EntryStorage storage;
};

// src: PDB 1.10.155
struct ThreadCombatState
{
    char pad0[0x128];
    CombatTimerArray* timerArray;
    __int64 timerIndex;
    char pad138[0x20];
};

// The per-thread combat state pointer slot.
extern __declspec(thread) unsigned int CombatBehaviorController_pCurrentThread;

// src: PDB 1.10.155 (CombatProjectileAimController::StopFiring)
struct CombatProjectileAimController;
extern void __fastcall CombatProjectileAimController_StopFiring(CombatProjectileAimController* controller);

// src: PDB 1.10.155
struct CombatBehaviorStack
{
    unsigned char* pBuffer;
    unsigned uiBufferSize;
    unsigned uiSize;
};

// src: PDB 1.10.155
struct CombatBehaviorThread
{
    CombatBehaviorStack Stack;
};

// src: PDB 1.10.155 (CombatBehaviorTreeNodeObjectBase<CombatBehaviorThrow>::Exit)
void __fastcall CombatBehaviorTreeNodeObjectBase_Exit(void* self, CombatBehaviorThread* apThread)
{
    ThreadCombatState* state = *(ThreadCombatState**)(unsigned long long*)&CombatBehaviorController_pCurrentThread;
    CombatTimerArray* timers = state->timerArray;
    __int64 timerIndex = state->timerIndex;

    CombatTimerEntry* entries;
    if (timers->flags & 0x80000000u)
        entries = timers->storage.inlineEntries;
    else
        entries = timers->storage.external;

    unsigned targetOffset = entries[(unsigned int)timerIndex].offset;
    unsigned long long address = targetOffset;
    address += *(unsigned long long*)timers;
    CombatProjectileAimController*& controller = *(CombatProjectileAimController**)address;
    if (controller)
        CombatProjectileAimController_StopFiring(controller);

    apThread->Stack.uiSize -= 4;
}
}   // namespace f4m_14089bc20

// @f4 0x14089c140
// CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextThrow,CombatBehaviorContextBase> >::LoadGame   combatblackboard.inl:644
namespace f4m_14089c150 {
// addr: 0x140886780
// src: reasoned name

extern "C" {
void* BSTSingletonImplicit_QInstance(void*);
uint32_t BGSLoadGameBuffer_LoadVariableSizedValue(void*);
void BSFixedString_ctor_2(void*);
void BGSLoadGameBuffer_LoadStringA(void*, void*);
bool FindCombatBlackboardMember(void*, void*);
void BSFixedString_dtor(void*);
}

static inline bool cmpslot(void** data, uint64_t off, void* local) { return FindCombatBlackboardMember(*(void**)((char*)data+off), local); }
struct ShapeList140886780 {
    void** data;
    char pad[8];
    uint32_t count;
};

struct ShapeOwner140886780 {
    char pad[0x24];
    uint32_t value;
};

struct Context140886780 {
    void CombatStaticBlackboard_LoadGame(void* arg2);
};

void Context140886780::CombatStaticBlackboard_LoadGame(void* arg2)
{
    void* arg1 = this;
    uint64_t local;
    ShapeList140886780* list = (ShapeList140886780*)BSTSingletonImplicit_QInstance(arg1);
    uint32_t num = BGSLoadGameBuffer_LoadVariableSizedValue(arg2);
    if (num == 0) return;

    uint64_t count = num;
    do {
        BSFixedString_ctor_2(&local);
        BGSLoadGameBuffer_LoadStringA(arg2, &local);

        uint32_t n = list->count;
        uint32_t index = 0xffffffff;
        for (uint32_t i = 0; i < n && index == 0xffffffff; ++i) {
            if (cmpslot(list->data, (uint64_t)i*8, &local))
                index = i;
        }

        void* item;
        if (index != 0xffffffff)
            item = *(void**)((char*)list->data + (uint64_t)index*8);
        else
            item = nullptr;

        uint32_t newVal = BGSLoadGameBuffer_LoadVariableSizedValue(arg2);
        uint32_t oldVal = ((ShapeOwner140886780*)arg2)->value;
        if (item) {
            void** vt = *(void***)item;
            uintptr_t off = *(uint32_t*)((char*)item + 0x10) + (uintptr_t)arg1;
            ((void(*)(void*, void*, uintptr_t))vt[7])(item, arg2, off);
        }
        uint32_t total = oldVal + newVal;
        if (((ShapeOwner140886780*)arg2)->value < total)
            ((ShapeOwner140886780*)arg2)->value = total;

        BSFixedString_dtor(&local);
    } while (--count != 0);
}
}   // namespace f4m_14089c150

// @f4 0x14089c360
// CombatBehaviorTreeCreateContextNode<CombatBehaviorContextThrow>::SaveGame   combatbehaviortreenode.inl:357
namespace f4m_14089c370 {
extern "C" void CombatStaticBlackboard_SaveGame(void* self, void* arg);
extern "C" void CombatObjectT_Save(void* self, void* arg);
extern "C" void BGSObjectInstance_SaveGame(void* self, void* arg);
extern "C" void BGSEquipIndex_SaveGame(void* self, void* arg);
extern "C" void AITimeStamp_SaveGame(void* self, void* arg);

struct Cls_14089c370 {
    void* base;
    uint8_t unk08[0x118];
    uint32_t offset120;
};

extern "C" void CombatBehaviorTreeCreateContextNode_SaveGame(Cls_14089c370* self, Cls_14089c370* arg, void* out)
{
    uint8_t* base = reinterpret_cast<uint8_t*>(arg->base) + arg->offset120;
    CombatStaticBlackboard_SaveGame(base, out);
    CombatObjectT_Save(out, *reinterpret_cast<void**>(base));
    BGSObjectInstance_SaveGame(base + 8, out);
    BGSEquipIndex_SaveGame(base + 0x18, out);
    AITimeStamp_SaveGame(base + 0x1c, out);
}
}   // namespace f4m_14089c370

// @f4 0x142a71a60
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a71a70 {
struct HandleTarget;

struct HandleEntry
{
    HandleTarget* target;
    uint32_t generation;
    uint32_t state;
};

enum { kHandleCount = 0x200000 };
extern HandleEntry DAT_1438cd038[kHandleCount];

void destroy_HandleEntries();
void atexit_f(void (*cleanup)());

void init_HandleEntries()
{
    int remaining = kHandleCount - 1;
    HandleEntry* entry = DAT_1438cd038;
    do
    {
        --remaining;
        entry->target = 0;
        ++entry;
    } while (remaining >= 0);
    return atexit_f(destroy_HandleEntries);
}
}   // namespace f4m_142a71a70

// @f4 0x142a71a90
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a71aa0 {
void BSReadWriteLock_ctor(void* object);
extern char BSPointerHandleManager_HandleManagerLock;

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a71aa0

// @f4 0x142a71aa0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a71ab0 {
__int64 __fastcall atexit_f(__int64);
__int64 __fastcall destroy_MaxKeyValue(void);

__int64 __fastcall init_MaxKeyValue()
{
  return atexit_f((__int64)destroy_MaxKeyValue);
}
}   // namespace f4m_142a71ab0

// @f4 0x142a71ab0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a71ac0 {
void destroy_MaxKeyValue_2();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a71ac0

// @f4 0x142a71ac0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142a71ad0 {
void destroy_MaxKeyValue_3();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142a71ad0

// @f4 0x142a71b10
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a71b20 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a71b20

// @f4 0x142a71b20
// `dynamic initializer for 'ThrowTree''   combatbehaviorrangedthrow.cpp:59
namespace f4m_142a71b30 {
// The global behavior tree object built here; only its vtable pointer is touched directly.  src: RTTI
struct CombatBehaviorTreeThrow {
    const void* const* vtable;
};

// the global tree instance
extern CombatBehaviorTreeThrow ThrowTree_f;
// vtable of CombatBehaviorTreeThrow (src: RTTI)
extern const void* const DAT_142d0e070[];

// CombatBehaviorTree base constructor (tree name).
void CombatBehaviorTree_ctor(void* tree, const char* name);
// destroys the global tree at exit
extern void destroy_ThrowTree();
int atexit_f(void (*func)());

// src: RTTI + STRING "Throw": dynamic initializer of the global CombatBehaviorTreeThrow
void InitCombatBehaviorTreeThrow()
{
    CombatBehaviorTree_ctor(&ThrowTree_f, "Throw");
    ThrowTree_f.vtable = DAT_142d0e070;
    atexit_f(destroy_ThrowTree);
}
}   // namespace f4m_142a71b30

// @f4 0x142a71b60
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a71b70 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Cache the reciprocal of the current scale.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a71b70

// @f4 0x142a71b80
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a71b90 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a71b90

// @f4 0x142a71ba0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a71bb0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a71bb0

// @f4 0x142a71bc0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a71bd0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a71bd0

// @f4 0x142a71be0
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a71bf0 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a5cc24;
extern float DAT_145a5cc28;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145a5cc24 = fBS2HkScaleSC_f;
	DAT_145a5cc28 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a71bf0

// @f4 0x142a71c10
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a71c20 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a5cc14;
extern float DAT_145a5cc18;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145a5cc14 = fHk2BSScaleSC;
	DAT_145a5cc18 = fHk2BSScaleSC;
}
}   // namespace f4m_142a71c20

// @f4 0x142bc5580
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bc5590 {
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
void DestroyNiPtrArray_142bc5590() {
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
}   // namespace f4m_142bc5590

// @f4 0x142bc55e0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bc55f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bc55f0

// @f4 0x142bc55f0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bc5600 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bc5600

// @f4 0x142bc5600
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bc5610 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bc5610

// @f4 0x142bc5610
// `dynamic atexit destructor for 'ThrowTree''
namespace f4m_142bc5620 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char ThrowTree_f;
void CombatBehaviorTree_dtor(void *object);

void destroy_ThrowTree_2() { CombatBehaviorTree_dtor(&ThrowTree_f); }
}   // namespace f4m_142bc5620
