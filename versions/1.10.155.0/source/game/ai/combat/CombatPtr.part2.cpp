#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x1409b3bf0
// CombatPtr::CombatPtr   combatptr.cpp:27
namespace f4m_1409b3c00 {
// src: reasoned name. The fields this function touches.
struct Record_1409b3c00 {
    const uint32_t* base;  // 0
    uint32_t offset;  // 8
};

// src: reasoned name. Keeps the base and the value relative to it; returns the record (a constructor, written out).
Record_1409b3c00* CombatPtr_ctor_2(Record_1409b3c00* record, const uint32_t* base, uint32_t value)
{
    record->base = base;
    record->offset = value - *base;
    return record;
}
}   // namespace f4m_1409b3c00

// @f4 0x1409b3c10
// CombatPtr::GetObjectA   combatptr.cpp:34
namespace f4m_1409b3c20 {
// src: reasoned name. A position: a pointer to a base and an offset from it (-1 when the base itself is meant).
struct BasedPosition {
    char* const* base;  // 00
    uint32_t offset;    // 08
};

// src: reasoned name. Resolves the position to an address.
char* CombatPtr_GetObjectA(const BasedPosition* position)
{
    uint32_t offset = position->offset;
    if (offset == 0xFFFFFFFF) {
        return reinterpret_cast<char*>(const_cast<char**>(position->base));
    }
    return *position->base + offset;
}
}   // namespace f4m_1409b3c20

// @f4 0x1409b3c30
// AutoSetCurrentCombatBehaviorThread::AutoSetCurrentCombatBehaviorThread   combatptr.cpp:42
namespace f4m_1409b3c40 {
// src: reasoned name. The state object of the running thread (an incomplete type; views are cast per use).
struct ThreadState;

extern __declspec(thread) ThreadState* CombatBehaviorController_pCurrentThread;  // this thread's current state object

// src: reasoned name. A guard that swaps the thread's state object for its lifetime.
struct ThreadStateGuard {
    ThreadState* saved;  // 00
};

// src: reasoned name (the guard's constructor, written out as a free function). Saves the current state object,
// installs the given one and returns the guard.
ThreadStateGuard* AutoSetCurrentCombatBehaviorThread_ctor(ThreadStateGuard* guard, ThreadState* state)
{
    ThreadState* saved = CombatBehaviorController_pCurrentThread;
    CombatBehaviorController_pCurrentThread = state;
    guard->saved = saved;
    return guard;
}
}   // namespace f4m_1409b3c40

// @f4 0x1409b3c60
// AutoSetCurrentCombatBehaviorThread::~AutoSetCurrentCombatBehaviorThread   combatptr.cpp:48
namespace f4m_1409b3c70 {
// src: reasoned name. The state object of the running thread (an incomplete type; views are cast per use).
struct ThreadState;

extern __declspec(thread) ThreadState* CombatBehaviorController_pCurrentThread;  // this thread's current state object

// src: reasoned name. A guard that swaps the thread's state object for its lifetime.
struct ThreadStateGuard {
    ThreadState* saved;  // 00
};

// src: reasoned name (the guard's destructor, written out as a free function). Puts the saved state object back.
void AutoSetCurrentCombatBehaviorThread_dtor(ThreadStateGuard* guard)
{
    CombatBehaviorController_pCurrentThread = guard->saved;
}
}   // namespace f4m_1409b3c70

// @f4 0x142a72f00
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a72f10 {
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
}   // namespace f4m_142a72f10

// @f4 0x142a72f30
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a72f40 {
void BSReadWriteLock_ctor(void* object);
extern char BSPointerHandleManager_HandleManagerLock;

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a72f40

// @f4 0x142bc5c90
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bc5ca0 {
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
}   // namespace f4m_142bc5ca0
