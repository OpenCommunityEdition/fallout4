#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x1408bf490
// CombatPathStartedEvent::CombatPathStartedEvent   combatevents.cpp:20
namespace f4m_1408bf4a0 {
// src: reasoned name. An object with a reference count at +0.
struct CountedAtZero {
    long refCount;  // 00
};

// src: reasoned name. A pair: an owner and a counted object it keeps a reference to.
struct OwnerAndCounted {
    void* owner;              // 00
    CountedAtZero* counted;   // 08
};

// src: reasoned name (a constructor, written out). Stores the owner and the counted object, taking a reference;
// returns the pair.
OwnerAndCounted* CombatPathStartedEvent_ctor(OwnerAndCounted* pair, void* owner, CountedAtZero* const* counted)
{
    pair->owner = owner;
    pair->counted = *counted;
    if (*counted) {
        _InterlockedIncrement(&(*counted)->refCount);
    }
    return pair;
}
}   // namespace f4m_1408bf4a0

// @f4 0x1408bf4b0
// CombatMovementRequestEvent::CombatMovementRequestEvent   combatevents.cpp:26
namespace f4m_1408bf4c0 {
void *CombatMovementRequestEvent_ctor(void *object, void *value) {
  *reinterpret_cast<void **>(object) = value;
  void *result = object;
  if (value) {
    _InterlockedIncrement(
        reinterpret_cast<long *>(static_cast<char *>(value) + 8));
  }
  return result;
}
}   // namespace f4m_1408bf4c0

// @f4 0x142a72640
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a72650 {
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
}   // namespace f4m_142a72650

// @f4 0x142a72670
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a72680 {
void BSReadWriteLock_ctor(void* object);
extern char BSPointerHandleManager_HandleManagerLock;

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a72680

// @f4 0x142bc5a90
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bc5aa0 {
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
void DestroyNiPtrArray_142bc5aa0() {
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
}   // namespace f4m_142bc5aa0
