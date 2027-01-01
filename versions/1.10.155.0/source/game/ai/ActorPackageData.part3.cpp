#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <stdint.h>
#include <emmintrin.h>
#include <stddef.h>
#include "NiPoint3.h"

// @f4 0x140e229b0
// ActorPackageData::CreateActorPackageDataFromType   actorpackagedata.cpp:57
namespace f4m_140e229c0 {
extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;

struct Object_140e229c0;

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void* MemoryManager_Allocate(uint64_t* heap, size_t size, uint32_t alignment, bool aligned);

Object_140e229c0* CustomActorPackageData_ctor(void* memory, void* package);
Object_140e229c0* UseWeaponActorPackageData_ctor(void* memory);
Object_140e229c0* GuardActorPackageData_ctor(void* memory);
Object_140e229c0* PatrolActorPackageData_ctor(void* memory);
Object_140e229c0* EscortActorPackageData_ctor(void* memory);

Object_140e229c0* ActorPackageData_CreateActorPackageDataFromType(int type)
{
    Object_140e229c0* result = 0;

    switch (type)
    {
    case 2:
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        if (void* memory = MemoryManager_Allocate(&DAT_1438cc980, 0x30, 0, false))
            result = EscortActorPackageData_ctor(memory);
        break;

    case 13:
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        if (void* memory = MemoryManager_Allocate(&DAT_1438cc980, 0x40, 0, false))
            result = PatrolActorPackageData_ctor(memory);
        break;

    case 14:
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        if (void* memory = MemoryManager_Allocate(&DAT_1438cc980, 0x48, 0, false))
            result = GuardActorPackageData_ctor(memory);
        break;

    case 16:
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        if (void* memory = MemoryManager_Allocate(&DAT_1438cc980, 0x10, 0, false))
            result = UseWeaponActorPackageData_ctor(memory);
        break;

    case 18:
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        if (void* memory = MemoryManager_Allocate(&DAT_1438cc980, 0x28, 0, false))
            result = CustomActorPackageData_ctor(memory, 0);
        break;
    }

    return result;
}
}   // namespace f4m_140e229c0

// @f4 0x142aa7880
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142aa7890 {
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
}   // namespace f4m_142aa7890

// @f4 0x142aa78b0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142aa78c0 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142aa78c0

// @f4 0x142bdf1d0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bdf1e0 {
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
}   // namespace f4m_142bdf1e0
