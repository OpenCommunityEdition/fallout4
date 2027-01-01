#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <new>
#include "NiPoint3.h"

// @f4 0x142bc89e0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bc89f0 {
struct HandleReference
{
    virtual ~HandleReference();
    virtual void DeleteThis();
    volatile long references;
};

struct HandleSlot
{
    HandleReference* object;
    uint32_t generation;
    uint32_t state;
};

extern HandleSlot DAT_1438cd038[0x200000];

void destroy_HandleEntries()
{
    int32_t index = 0x1fffff;
    HandleSlot* slot = DAT_1438cd038 + 0x200000;
    do {
        HandleReference* object = (--slot)->object;
        if (object && !(_InterlockedDecrement(&object->references) & 0x3ff))
            object->DeleteThis();
    } while (--index >= 0);
}
}   // namespace f4m_142bc89f0
