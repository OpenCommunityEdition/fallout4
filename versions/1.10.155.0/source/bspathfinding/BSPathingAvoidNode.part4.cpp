#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <new>

// @f4 0x142519a80
// BSPathingAvoidNodeArray::Clone   bspathingavoidnode.cpp:126
namespace f4m_142519a90 {
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);

inline MemoryManager& GetMemoryManager() {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

struct ChildList;
void BSTArrayHeapAllocator_ctor(ChildList* list);
void BSTArrayBase_ctor(void* base);

// A heap-allocated BSTArray with a trailing counter.  src: modding community (BSTArray)
struct ChildList {
    ChildList() {
        BSTArrayHeapAllocator_ctor(this);
        BSTArrayBase_ctor(&size);
        count = 0;
    }

    void* data;
    uint32_t capacity;
    uint32_t unk0c;
    uint32_t size;
    uint32_t unk14;
    uint32_t count;
    uint32_t unk1c;
};

struct ChildOwner;
void BSTArray_CopyTo(ChildOwner* owner, ChildList* list);

// Creates a child list and registers it with owner.
ChildList* BSPathingAvoidNodeArray_Clone(ChildOwner* owner) {
    void* memory = GetMemoryManager().Allocate(sizeof(ChildList), 0, false);
    ChildList* list = memory ? new (memory) ChildList() : 0;
    BSTArray_CopyTo(owner, list);
    return list;
}
}   // namespace f4m_142519a90
