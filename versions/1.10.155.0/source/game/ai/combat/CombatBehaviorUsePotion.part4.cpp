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
