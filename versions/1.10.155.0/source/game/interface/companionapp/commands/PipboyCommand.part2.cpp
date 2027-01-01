#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x1409f9580
// PipboyCommand::Validate   pipboycommand.cpp:46
namespace f4m_1409f9590 {
// src: reasoned name unknown; kept as the placeholder.

extern void* DAT_1458d0af0;
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

bool PipboyDataManager_IsReadOnly(void* obj);
void MemoryManager_UpdateInitState(void* heap, int* state);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t align, bool aligned);
void* PipboyCommandResult_ctor(void* mem, uint32_t count, uint64_t a, uint64_t b);

struct Owner1409f9590 {
    virtual void unk00();
    virtual void unk08();
    virtual void* unk10();
    uint32_t unk08val;
    uint32_t pad0c;
    void* unk10ptr;
    uint64_t unk18;
    uint8_t unk20;

    void PipboyCommand_Validate();
};

// Creates the backing object: a fresh heap object when allowed, otherwise the virtual default.
void Owner1409f9590::PipboyCommand_Validate()
{
    if (!unk20 && PipboyDataManager_IsReadOnly(DAT_1458d0af0)) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        void* mem = MemoryManager_Allocate(&DAT_1438cc980, 0x10, 0, false);
        unk10ptr = mem ? PipboyCommandResult_ctor(mem, unk08val, 0, 0) : mem;
    } else {
        unk10ptr = unk10();
    }
}
}   // namespace f4m_1409f9590

// @f4 0x142a76310
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a76320 {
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
}   // namespace f4m_142a76320

// @f4 0x142a76340
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a76350 {
void BSReadWriteLock_ctor(void* object);
extern char BSPointerHandleManager_HandleManagerLock;

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a76350

// @f4 0x142bc7440
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bc7450 {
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
void DestroyNiPtrArray_142bc7450() {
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
}   // namespace f4m_142bc7450
