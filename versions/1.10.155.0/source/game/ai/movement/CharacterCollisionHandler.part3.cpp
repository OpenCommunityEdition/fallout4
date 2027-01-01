#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <atomic>
#include <intrin.h>

// @f4 0x140f244e0
// CharacterCollisionHandler::CharacterCollisionHandler   charactercollisionhandler.cpp:28
namespace f4m_140f244f0 {
extern const void* const DAT_142d47298[];
extern const void* const DAT_142d472b0[];

// src: RTTI
struct CharacterCollisionHandler
{
    const void* const* vtable;  
    uint8_t unk08;              
    uint8_t unk09;              
    uint8_t unk0a;              
};

extern CharacterCollisionHandler* DAT_145ad2f70;
extern CharacterCollisionHandler* DAT_145aa4720;

CharacterCollisionHandler* CharacterCollisionHandler_ctor(CharacterCollisionHandler* object)
{
    uint8_t* first = &object->unk08;
    DAT_145ad2f70 = first ? (CharacterCollisionHandler*)(first - 8) : 0;
    object->vtable = DAT_142d47298;

    uint8_t* second = &object->unk09;
    DAT_145aa4720 = second ? (CharacterCollisionHandler*)(second - 9) : 0;
    object->unk0a = 1;
    object->vtable = DAT_142d472b0;
    return object;
}
}   // namespace f4m_140f244f0

// @f4 0x140f24af0
// CharacterCollisionHandler::`scalar deleting destructor'
namespace f4m_140f24b00 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern int DAT_1438cce00;
extern unsigned char DAT_142d47298[];
extern unsigned char DAT_1438cc980[];
extern void* DAT_145aa4720;
extern void* DAT_145ad2f70;
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* CharacterCollisionHandler_scalar_deleting_destructor(Object* apArg1, unsigned char apArg2)
{
    DAT_145aa4720 = 0;
    apArg1->m0 = DAT_142d47298;
    DAT_145ad2f70 = 0;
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
}   // namespace f4m_140f24b00

// @f4 0x142aae410
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142aae420 {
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
}   // namespace f4m_142aae420

// @f4 0x142aae440
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142aae450 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142aae450

// @f4 0x142be4f20
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142be4f30 {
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
}   // namespace f4m_142be4f30
