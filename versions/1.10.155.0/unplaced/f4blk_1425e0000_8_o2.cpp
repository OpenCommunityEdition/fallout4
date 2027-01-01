#include "f4_common.h"
#include <string.h>
#include <algorithm>
#include <cstring>
#include <atomic>


// 1.10.163: 0x1425e8160
namespace f4m_1425e8160 {
struct HeapItem;

typedef bool (*HeapItemLess)(HeapItem* left, HeapItem* right);

// Heap push step (std::_Push_heap): moves the hole up past parents that order before value, then fills it.
void FUN_1425e8160(HeapItem** first, ptrdiff_t hole, ptrdiff_t top, HeapItem*& value, HeapItemLess less)
{
    for (ptrdiff_t index = (hole - 1) / 2; top < hole && less(first[index], value); index = (hole - 1) / 2)
    {
        first[hole] = first[index];
        hole = index;
    }
    first[hole] = value;
}
}   // namespace f4m_1425e8160
