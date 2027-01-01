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

// @f4 0x1417c2520
// hkAlgorithm::quickSortRecursive<hknpSparseCompactMapUtil::Entry,hkAlgorithm::less<hknpSparseCompactMapUtil::Entry> >   hksort.inl:92
namespace f4m_1417c2530 {
class hknpSparseCompactMapUtil
{
public:
    struct Entry
    {
        bool operator<(const Entry& other) const { return m_key < other.m_key; }

        unsigned int m_key;
        unsigned int m_value;
    };
};

namespace hkAlgorithm
{
    template<typename T>
    inline void swap(T& x, T& y)
    {
        T t(x);
        x = y;
        y = t;
    }

    template<typename T>
    class less
    {
    public:
        bool operator()(const T& a, const T& b) { return a < b; }
    };

    // Sorts pArr[d..h] (inclusive): partition around the middle element, recurse left, loop right.
    // src: PC_PDB_2019 0x1417c2530
    template<typename T, typename L>
    void quickSortRecursive(T* pArr, int d, int h, L cmpLess)
    {
        int i;
        int j;
        T str;
    begin:
        j = h;
        i = d;
        str = pArr[(d + h) >> 1];
        do
        {
            while (cmpLess(pArr[i], str))
            {
                i++;
            }
            while (cmpLess(str, pArr[j]))
            {
                j--;
            }
            if (j >= i)
            {
                if (j != i)
                {
                    swap(pArr[j], pArr[i]);
                }
                j--;
                i++;
            }
        } while (i <= j);

        if (d < j)
        {
            quickSortRecursive(pArr, d, j, cmpLess);
        }
        if (i < h)
        {
            d = i;
            goto begin;
        }
    }

    typedef hknpSparseCompactMapUtil::Entry Entry;
    template void quickSortRecursive<Entry, less<Entry> >(Entry* pArr, int d, int h, less<Entry> cmpLess);
}
}   // namespace f4m_1417c2530
