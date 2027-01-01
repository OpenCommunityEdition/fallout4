#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include <emmintrin.h>
#include "MemoryManager.h"
#include <stddef.h>
#include <stdint.h>
#include <windows.h>
#include <new>

// @f4 0x140f1e810
// TESActionData::GetActorState   tesactiondata.cpp:30
namespace f4m_140f1e820 {
// The actor state of the action's reference at +8: when it is an actor (ACHR), its ActorState base; otherwise null.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: RTTI (TESForm); formType after CommonLibF4 TESForms.h
class TESForm
{
public:
    virtual ~TESForm();

    unsigned char unknown008[0x12];
    uint8_t formType;   // 1A (ENUM_FORM_ID: 0x41 is kACHR)
};

// src: RTTI (TESObjectREFR); its bases and members up to +0x110 as one block
class TESObjectREFR : public TESForm
{
public:
    unsigned char unknown020[0xF0];
};

// src: RTTI (MagicTarget; a base of Actor at +0x110)
class MagicTarget
{
public:
    virtual ~MagicTarget();

    unsigned char unknown008[0x10];
};

// src: RTTI (ActorState; a base of Actor at +0x128)
class ActorState
{
public:
    virtual ~ActorState();
};

// src: RTTI (Actor; TESObjectREFR at +0, MagicTarget at +0x110, ActorState at +0x128)
class Actor : public TESObjectREFR, public MagicTarget, public ActorState
{
};

// src: RTTI (TESActionData; bases BGSActionData, ActionInput); the reference field is named by its offset
class TESActionData
{
public:
    virtual ~TESActionData();
    ActorState* TESActionData_GetActorState() const;

    TESObjectREFR* unknown008;   // 008
};

ActorState* TESActionData::TESActionData_GetActorState() const
{
    TESObjectREFR* reference = unknown008;
    Actor* actor = NULL;
    if (reference)
        actor = reference->formType == 0x41 ? static_cast<Actor*>(reference) : NULL;
    return actor;
}
}   // namespace f4m_140f1e820

// @f4 0x142aade40
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142aade50 {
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
}   // namespace f4m_142aade50

// @f4 0x142aade70
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142aade80 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142aade80

// @f4 0x142be4cc0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142be4cd0 {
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
}   // namespace f4m_142be4cd0
