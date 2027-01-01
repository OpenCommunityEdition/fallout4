#include "f4_common.h"
#include <new>
#include <intrin.h>
#include <algorithm>


// 1.10.163: 0x1425e7bb0
namespace f4m_1425e7bb0 {
class SortedItem;

// Insertion-sorts [first, last) by less (the standard library's insertion sort for pointer ranges).
void FUN_1425e7bb0(SortedItem** first, SortedItem** last, bool (*less)(SortedItem*, SortedItem*)) {
    if (first != last) {
        for (SortedItem** next = first; ++next != last;) {
            SortedItem** next1 = next;
            SortedItem* value = *next;
            if (less(value, *first)) {
                std::move_backward(first, next, ++next1);
                *first = value;
            } else {
                for (SortedItem** first1 = next1; less(value, *--first1); next1 = first1) {
                    *next1 = *first1;
                }
                *next1 = value;
            }
        }
    }
}
}   // namespace f4m_1425e7bb0

// 1.10.163: 0x1425e7cb0
namespace f4m_1425e7cb0 {
struct SortedRecord;
typedef bool (*RecordLess)(const SortedRecord* entry, const SortedRecord* key);

SortedRecord* const* FUN_1425e7cb0(SortedRecord* const* first, SortedRecord* const* last,
                                   SortedRecord* const& key, RecordLess less)
{
    ptrdiff_t count = last - first;
    while (count > 0)
    {
        const ptrdiff_t half = count / 2;
        SortedRecord* const* middle = first + half;
        if (less(*middle, key))
        {
            first = middle + 1;
            count -= half + 1;
        }
        else
        {
            count = half;
        }
    }
    return first;
}
}   // namespace f4m_1425e7cb0

// 1.10.163: 0x1425e7d40
namespace f4m_1425e7d40 {
// Configuration entry managed by the Bethesda.net configuration heap.
struct ConfigurationEntry;

typedef bool (*PredFn)(ConfigurationEntry*, ConfigurationEntry*);

// Move the hole at _Hole toward _Bottom, then push _Val into it.
static void adjustHeap(ConfigurationEntry** first, __int64 hole, __int64 bottom,
                       ConfigurationEntry* val, PredFn pred)
{
    __int64 top = hole;
    __int64 idx = 2 * hole + 2;
    for (; idx < bottom; idx = 2 * idx + 2)
    {
        if (pred(first[idx], first[idx - 1]))
            --idx;
        first[hole] = first[idx];
        hole = idx;
    }
    if (idx == bottom)
    {
        first[hole] = first[bottom - 1];
        hole = bottom - 1;
    }
    for (__int64 parent = (hole - 1) / 2; top < hole; parent = (parent - 1) / 2)
    {
        if (!pred(first[parent], val))
            break;
        first[hole] = first[parent];
        hole = parent;
    }
    first[hole] = val;
}

// Rearrange the range [first, last) into a heap using the supplied predicate.
// src: PDB 1.10.155 (std::_Make_heap<ConfigurationEntry**, __int64, ...>)
void MakeConfigurationHeap(ConfigurationEntry** first, ConfigurationEntry** last,
                   bool (*pred)(ConfigurationEntry*, ConfigurationEntry*),
                   __int64* formalDiff, ConfigurationEntry** formalVal)
{
    __int64 bottom = last - first;
    for (__int64 hole = bottom / 2; hole > 0; )
    {
        --hole;
        ConfigurationEntry* val = first[hole];
        adjustHeap(first, hole, bottom, val, pred);
    }
}
}   // namespace f4m_1425e7d40

// 1.10.163: 0x1425e7ee0
namespace f4m_1425e7ee0 {
typedef void* Predicate;
struct Entry;
typedef Entry* EP;
void FUN_1425e7e60(EP*, EP*, EP*, Predicate);
void FUN_1425e7ee0(EP* first, EP* middle, EP* last, Predicate pred) {
    if (40 < last-first) {
        ptrdiff_t step=(last-first+1)/8;
        FUN_1425e7e60(first,first+step,first+2*step,pred);
        FUN_1425e7e60(middle-step,middle,middle+step,pred);
        FUN_1425e7e60(last-2*step,last-step,last,pred);
        FUN_1425e7e60(first+step,middle,last-step,pred);
    } else FUN_1425e7e60(first,middle,last,pred);
}
}   // namespace f4m_1425e7ee0
