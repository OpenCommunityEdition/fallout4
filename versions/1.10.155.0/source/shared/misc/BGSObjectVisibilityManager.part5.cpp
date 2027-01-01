#include "f4_common.h"
#include "TESForm.h"
#include "NiPoint3.h"
#include <string.h>
#include <stdint.h>
#include <cstdint>
#include "MemoryManager.h"
#include <emmintrin.h>

// @f4 0x1401baaa0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BGSObjectVisibilityManager::ObjectVisibilityData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHe   bstscattertable.h:829
namespace f4m_1401baab0 {
struct Entry {
    char payload[0x20];
    void* marker;
};

struct Iterator {
    Entry* current;
    Entry* end;
};

Iterator* BSTScatterTableBase_ConstIterator_op_increment(Iterator* iterator)
{
    do {
        ++iterator->current;
    } while (iterator->current < iterator->end && !iterator->current->marker);
    return iterator;
}
}   // namespace f4m_1401baab0
