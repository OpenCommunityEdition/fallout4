#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x14082db70
// InitCameraShake   camerashake.cpp:66
namespace f4m_14082db80 {
struct LazyStatic;
struct LazyResult;

LazyResult* ShakeData_ctor(LazyStatic* object);  // sets up the static object and returns what it provides

extern LazyStatic DAT_145a589f0;   // the static object
extern LazyResult* DAT_145a589e0;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object the first time.
void InitCameraShake()
{
    if (!DAT_145a589e0) {
        DAT_145a589e0 = ShakeData_ctor(&DAT_145a589f0);
    }
}
}   // namespace f4m_14082db80

// @f4 0x14082dba0
// FreeCameraShake   camerashake.cpp:72
namespace f4m_14082dbb0 {
extern void* DAT_145a589e0;
void ShakeData_dtor(void*);

void FreeCameraShake()
{
    if (DAT_145a589e0 != 0)
    {
        ShakeData_dtor(DAT_145a589e0);
        DAT_145a589e0 = 0;
    }
}
}   // namespace f4m_14082dbb0

// @f4 0x142a6d050
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a6d060 {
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
}   // namespace f4m_142a6d060

// @f4 0x142a6d080
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a6d090 {
extern uint8_t BSPointerHandleManager_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_HandleManagerLock(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a6d090

// @f4 0x142bc2dd0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bc2de0 {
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
void DestroyNiPtrArray_142bc2de0() {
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
}   // namespace f4m_142bc2de0
