#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141ac4f80
// hkTrackerRefPtrLayoutHandler::getReferences   hktrackerrefptrlayouthandler.cpp:17
namespace f4m_141ac4f90 {
struct EntryArray_141ac0a70;

struct PtrArray_141ac4f90 {
    uint64_t* data;     
    uint32_t unk08;     
    uint32_t unk0c;     
};

struct Owner_141ac4f90 {
    uint32_t unk00;     
    uint32_t unk04;     
    uint32_t unk08;     
    uint32_t unk0c;     
    uint32_t unk10;     
    uint32_t unk14;     
    uint32_t unk18;     
    uint32_t unk1c;     
    PtrArray_141ac4f90 array;  
};

extern uint32_t hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserveMore(void*,EntryArray_141ac0a70*,uint32_t);

void hkTrackerRefPtrLayoutHandler_getReferences(Owner_141ac4f90* unused, Owner_141ac4f90* owner, uint64_t* source)
{
    if (source == 0)
        return;

    PtrArray_141ac4f90* array = &owner->array;
    uint64_t value = *source;

    if (array->unk08 == (array->unk0c & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, (EntryArray_141ac0a70*)array, 8);

    array->data[(int64_t)(int32_t)array->unk08] = value;
    array->unk08++;
}
}   // namespace f4m_141ac4f90

// @f4 0x141ac4fe0
// hkTrackerRefPtrLayoutHandler::getSize   hktrackerrefptrlayouthandler.cpp:29
namespace f4m_141ac4ff0 {
// Virtual slot 1 of CombatBlackboardMember<CombatBlackboardMemberBase, NiPointer<CombatCoverLocation>>:
// a constant accessor returning 8.
int hkTrackerRefPtrLayoutHandler_getSize()
{
    return 8;
}
}   // namespace f4m_141ac4ff0
