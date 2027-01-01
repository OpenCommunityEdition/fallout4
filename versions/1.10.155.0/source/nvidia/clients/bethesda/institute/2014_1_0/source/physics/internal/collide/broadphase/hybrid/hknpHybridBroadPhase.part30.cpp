#include "f4_common.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include <windows.h>
#include <cstdint>

// @f4 0x141797a50
// hkAlgorithm::quickSort<TreeSortData,hkAlgorithm::less<TreeSortData> >   hksort.inl:143
namespace f4m_141797a60 {
// The one-byte ordering predicate the range sort is given.
struct BSSortLess
{
    unsigned char m_value;   // 0x00
};

// The recursive worker of the range sort (a template instantiation).
void hkAlgorithm_quickSortRecursive_2(void* apData, int start, int end, BSSortLess less);

// src: PC_PDB_2019 0x141797a60
void hkAlgorithm_quickSort_2(void* apData, int count, BSSortLess less)
{
    if (count > 1)
        hkAlgorithm_quickSortRecursive_2(apData, 0, count - 1, less);
}
}   // namespace f4m_141797a60
