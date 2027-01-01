#include "f4_common.h"
#include <new>
#include <stdint.h>
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x1400dfc20
// BSMultiBoundAABB::operator new   bsmultiboundaabb.h:49
namespace f4m_1400dfc20 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);

void* BSMultiBoundAABB_op_new(uint64_t size)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    return MemoryManager_Allocate(DAT_1438cc980, size, 16, true);
}
}   // namespace f4m_1400dfc20

// @f4 0x1400dfdc0
// BSMultiBoundNode::SetMultiBound   bsmultiboundnode.h:63
namespace f4m_1400dfdc0 {
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long refCount;
};

struct RefHolder140 {
    NiRefObject*& GetObject() { return *reinterpret_cast<NiRefObject**>(reinterpret_cast<uint8_t*>(this) + 0x140); }

    void BSMultiBoundNode_SetMultiBound(NiRefObject* object);
};

// Replaces the held object pointer, adjusting both reference counts.
void RefHolder140::BSMultiBoundNode_SetMultiBound(NiRefObject* object)
{
    NiRefObject*& slot = GetObject();
    NiRefObject* old = slot;
    if (old != object) {
        if (object)
            _InterlockedIncrement(&object->refCount);
        slot = object;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            old->DeleteThis();
    }
}
}   // namespace f4m_1400dfdc0

// @f4 0x1429a7700
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_1429a7710 {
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
}   // namespace f4m_1429a7710

// @f4 0x142b551a0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142b551b0 {
class BSHandleRefObject142b551b0 {
public:
    virtual ~BSHandleRefObject142b551b0();
    virtual void DeleteThis();

    volatile long referenceCountAndFlags;
};

struct ObjectHandleSlot142b551b0 {
    BSHandleRefObject142b551b0* object;
    uint64_t handleState;
};

const int objectHandleSlotCount = 1 << 21;
extern ObjectHandleSlot142b551b0 DAT_1438cd038[objectHandleSlotCount];

// src: reasoned name from releasing every object reference in the global handle table.
void ReleaseObjectHandleTable_142b551b0()
{
    const long referenceCountMask = 0x3ff;
    int remaining = objectHandleSlotCount - 1;
    ObjectHandleSlot142b551b0* slot = DAT_1438cd038 + objectHandleSlotCount;
    do {
        BSHandleRefObject142b551b0* object = (--slot)->object;
        if (object && (_InterlockedDecrement(&object->referenceCountAndFlags) & referenceCountMask) == 0) {
            object->DeleteThis();
        }
    } while (--remaining >= 0);
}
}   // namespace f4m_142b551b0
