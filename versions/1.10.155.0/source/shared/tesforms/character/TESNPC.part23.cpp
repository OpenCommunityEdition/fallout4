#include "f4_common.h"
#include "BSTArray.h"
#include <string.h>
#include "BSSimpleList.h"
#include "BSFixedString.h"
#include "NiObject.h"
#include "NiRefObject.h"
#include <float.h>
#include <stdint.h>
#include "NiPoint3.h"
#include <new>
#include <type_traits>
#include <stddef.h>
#include "MemoryManager.h"
#include "TESForm.h"
#include <emmintrin.h>
#include <intrin.h>
#include "BSScrapArray.h"
#include "NiExtraData.h"
#include "BSSpinLock.h"
#include <atomic>
#include <cstdint>
#include "Setting.h"
#include <stdlib.h>
#include "BSHandleRefObject.h"
#include "NiPointer.h"

// @f4 0x1405c6c10
// TESNPC::ForEachHeadPart<TESNPCHelper::MergeHeadPartsFunctor>   tesnpc.h:507
namespace f4m_1405c6c20 {
struct Container {
    uint8_t pad0[0x2d0];
    void** items;
    uint8_t pad2d8[0x10];
    uint8_t smallCount;
};

bool TESNPC_QUsingAlternateHeadPartList(Container* c);
void** TESNPC_GetAlternateHeadPartList(Container* c);
uint32_t TESNPC_GetAlternateHeadPartListSize(Container* c);
uint32_t TESNPCHelper_MergeHeadPartsFunctor_op_call(void* target, void* item);

void TESNPC_ForEachHeadPart(Container* c, void* target)
{
    void** items = c->items;
    uint32_t count = c->smallCount;
    if (TESNPC_QUsingAlternateHeadPartList(c))
    {
        items = TESNPC_GetAlternateHeadPartList(c);
        count = TESNPC_GetAlternateHeadPartListSize(c);
    }
    uint32_t ok = 1;
    uint32_t i = 0;
    while (count != 0 && ok == 1)
    {
        ok = TESNPCHelper_MergeHeadPartsFunctor_op_call(target, *items);
        ++i;
        ++items;
        if (!(i < count))
            break;
    }
}
}   // namespace f4m_1405c6c20
