#include "f4_common.h"
#include "MemoryManager.h"
#include <vector>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>
#include "NiPoint3.h"
#include "BSFixedString.h"
#include <new>
#include <string.h>

// @f4 0x1402a3dc0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BGSCharacterMorph::TransformMinMax *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocato   bstscattertable.h:829
namespace f4m_1402a3dd0 {
struct Elem_1402a3dd0 { char pad0[0x10]; void* p; };
struct It_1402a3dd0 { Elem_1402a3dd0* cur; Elem_1402a3dd0* end; };
It_1402a3dd0* BSTScatterTableBase_ConstIterator_op_increment(It_1402a3dd0* it)
{
    Elem_1402a3dd0* end = it->end;
    do {
        it->cur = (Elem_1402a3dd0*)((char*)it->cur + 0x18);
    } while (it->cur < end && it->cur->p == 0);
    return it;
}
}   // namespace f4m_1402a3dd0
