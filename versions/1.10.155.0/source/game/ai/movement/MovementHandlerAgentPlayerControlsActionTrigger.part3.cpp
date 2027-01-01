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
