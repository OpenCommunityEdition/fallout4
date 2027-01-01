#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include <windows.h>
#include "NiPoint3.h"
#include "MemoryManager.h"

// @f4 0x140699cb0
// ActorCause::DecRefCount   actorcause.cpp:135
namespace f4m_140699cc0 {
extern "C" void ActorCause_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Cls_140699cc0 {
    uint8_t unk00[0x14];
    volatile long refCount;
};

extern "C" void ActorCause_DecRefCount(Cls_140699cc0* self)
{
    if (_InterlockedDecrement(&self->refCount) == 0 && self != nullptr) {
        ActorCause_dtor(self);
        if (DAT_1438cce00 != 2U) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, self, false);
    }
}
}   // namespace f4m_140699cc0

// @f4 0x14069a070
// ActorCause::LoadGame   actorcause.cpp:170
namespace f4m_14069a080 {
extern "C" void BGSLoadGameBuffer_LoadDataEndian(void* self, void* src, uint32_t a, uint32_t b);
extern "C" void BGSLoadGameBuffer_LoadFormID(void* self, void* src);

extern "C" void ActorCause_LoadGame(void* self, void* src)
{
    BGSLoadGameBuffer_LoadDataEndian(src, reinterpret_cast<uint8_t*>(self) + 4, 12, 4);
    BGSLoadGameBuffer_LoadDataEndian(src, reinterpret_cast<uint8_t*>(self) + 0x10, 4, 4);
    BGSLoadGameBuffer_LoadFormID(src, self);
}
}   // namespace f4m_14069a080

// @f4 0x14069aab0
// ActorCause::`scalar deleting destructor'
namespace f4m_14069aac0 {
extern unsigned int DAT_1438cce00;      // pool state word
extern unsigned char DAT_1438cc980[];   // pool lock storage

void ActorCause_dtor(void* self);
void MemoryManager_UpdateInitState(void* lock, void* state);
void MemoryManager_Deallocate(void* lock, void* data, unsigned int flags);

// Notifies the object, then optionally registers it with the guarded pool;
// hands back the same pointer.
void* ActorCause_scalar_deleting_destructor(void* self, unsigned int flags)
{
    ActorCause_dtor(self);

    if ((flags & 1) != 0) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, self, 0);
    }

    return self;
}
}   // namespace f4m_14069aac0

// @f4 0x142a553e0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a553f0 {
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
}   // namespace f4m_142a553f0

// @f4 0x142a55410
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a55420 {
extern uint8_t BSPointerHandleManager_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_HandleManagerLock(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a55420

// @f4 0x142bb7ed0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bb7ee0 {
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
void DestroyNiPtrArray_142bb7ee0() {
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
}   // namespace f4m_142bb7ee0
