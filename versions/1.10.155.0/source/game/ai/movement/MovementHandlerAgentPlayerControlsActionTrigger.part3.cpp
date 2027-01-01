#include "f4_common.h"
#include "MemoryManager.h"
#include "BSFixedString.h"
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x140f38e30
// MovementHandlerAgentPlayerControlsActionTrigger::Activate   movementhandleragentplayercontrolsactiontrigger.cpp:34
namespace f4m_140f38e40 {
class FormHandle {
public:
    FormHandle(const FormHandle& other) : value(other.value) {}
    FormHandle& operator=(const FormHandle& other) { value = other.value; return *this; }

    uint32_t value;
};

class LinkedForm {
public:
    uint8_t unk00[0x1a];
    uint8_t formType;

    FormHandle Actor_GetActorHandle();
};

class IdSource {
public:
    virtual void Unk00();
    virtual uint32_t GetId();
};

struct HandleWatcher {
    uint64_t unk00;
    uint64_t unk08;
    IdSource* source;
    uint64_t unk18;
    FormHandle handle;
};

LinkedForm* TESForm_GetFormByNumericID(uint32_t id);
class HandleRegistry;
extern HandleRegistry* DAT_1459da218;
void PlayerControls_RegisterActor(HandleRegistry* registry, FormHandle* handle);

// Looks up the source's form; for type 0x41 stores its handle and registers it.
void MovementHandlerAgentPlayerControlsActionTrigger_Activate(HandleWatcher* watcher) {
    LinkedForm* form = TESForm_GetFormByNumericID(watcher->source->GetId());
    if (form && form->formType == 0x41) {
        watcher->handle = form->Actor_GetActorHandle();
        if (DAT_1459da218) {
            PlayerControls_RegisterActor(DAT_1459da218, &watcher->handle);
        }
    }
}
}   // namespace f4m_140f38e40

// @f4 0x140f39450
// BSTDerivedCreator<MovementHandlerAgentPlayerControlsActionTrigger,MovementAgent>::Create   bstcreatefactory.h:110
namespace f4m_140f39460 {
// BSTDerivedCreator<MovementHandlerAgentPlayerControlsActionTrigger, MovementAgent>::Create: allocates the
// 0x28-byte agent from the engine heap, runs the MovementHandlerAgent base constructor, installs the derived
// primary and secondary vtables, then zeroes the agent's own trailing field.
// src: reasoned name unknown; kept as the placeholder.

extern uint8_t DAT_1438cc980[];   // the engine heap
extern int32_t DAT_1438cce00;     // its initialisation state (2 = ready)

void MemoryManager_UpdateInitState(void* heap, int32_t* state);
void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool aligned);
void MovementHandlerAgent_ctor(void* agent) throw();   // MovementHandlerAgent base constructor

extern const uint8_t DAT_142d47d68[];   // MovementHandlerAgentPlayerControlsActionTrigger primary vtable
extern const uint8_t DAT_142d47de0[];   // its secondary vtable

// The MovementHandlerAgent part with the derived vtables installed.
struct AgentBase140f39460 {
    AgentBase140f39460()
    {
        MovementHandlerAgent_ctor(this);
        vtable = DAT_142d47d68;
        vtable18 = DAT_142d47de0;
    }

    const void* vtable;     // 00
    uint8_t unk08[0x10];    // 08
    const void* vtable18;   // 18
};

// Zero-initialised 32-bit field owned by the derived agent.
struct Field140f39460 {
    Field140f39460() : value(0) {}

    uint32_t value;
};

struct Agent140f39460 : public AgentBase140f39460 {
    static void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return MemoryManager_Allocate(DAT_1438cc980, size, 0, false);
    }

    Field140f39460 unk20;   // 20
};

struct Creator140f39460 {
    Agent140f39460* BSTDerivedCreator_Create();
};

Agent140f39460* Creator140f39460::BSTDerivedCreator_Create()
{
    return new Agent140f39460;
}
}   // namespace f4m_140f39460

// @f4 0x142aaec50
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142aaec60 {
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
}   // namespace f4m_142aaec60

// @f4 0x142aaec80
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142aaec90 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142aaec90

// @f4 0x142be5190
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142be51a0 {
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
void DestroyNiPtrArray_142be51a0() {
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
}   // namespace f4m_142be51a0

// @f4 0x142be5220
// `anonymous namespace'::`dynamic atexit destructor for 'autoRegisterMovementHandlerAgentPlayerControlsActionTrigger''
namespace f4m_142be5230 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c69048;
extern void* DAT_145ad3a00;

void destroy_autoRegisterMovementHandlerAgentPlayerControlsActionTrigger()
{
    DAT_145ad3a00 = &DAT_142c69048;
}
}   // namespace f4m_142be5230
