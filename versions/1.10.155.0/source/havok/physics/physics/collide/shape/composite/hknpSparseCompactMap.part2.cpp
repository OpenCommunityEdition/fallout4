#include "f4_common.h"
#include <emmintrin.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x1417c24c0
// hknpSparseCompactMapUtil::sort   hknpsparsecompactmap.cpp:19
namespace f4m_1417c24d0 {
// addr: 0x1418fb330
// src: reasoned name

struct SubTask1418fb330
{
};

struct Less1418fb330
{
};

extern "C" void hkAlgorithm_quickSortRecursive(SubTask1418fb330* arr, int low, int high, Less1418fb330 comp);

void hknpSparseCompactMapUtil_sort(SubTask1418fb330* arr, int size)
{
    Less1418fb330 comp = {};
    if (size > 1)
        hkAlgorithm_quickSortRecursive(arr, 0, size - 1, comp);
}
}   // namespace f4m_1417c24d0
