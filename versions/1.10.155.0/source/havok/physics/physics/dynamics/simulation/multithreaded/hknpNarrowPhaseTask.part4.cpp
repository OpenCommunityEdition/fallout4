#include "f4_common.h"
#include <cstdint>
#include <new>
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <emmintrin.h>

// @f4 0x1418fb320
// hkAlgorithm::quickSort<hknpNarrowPhaseTask::ExistingPairsSubTask>   hksort.h:190
namespace f4m_1418fb330 {
// addr: 0x1418fb330
// src: reasoned name

struct SubTask1418fb330
{
};

struct Less1418fb330
{
};

extern "C" void hkAlgorithm_quickSortRecursive(SubTask1418fb330* arr, int low, int high, Less1418fb330 comp);

void hkAlgorithm_quickSort(SubTask1418fb330* arr, int size)
{
    Less1418fb330 comp = {};
    if (size > 1)
        hkAlgorithm_quickSortRecursive(arr, 0, size - 1, comp);
}
}   // namespace f4m_1418fb330

// @f4 0x1418fb340
// hkAlgorithm::quickSort<hknpNarrowPhaseTask::ExistingPairsSubTask,hkAlgorithm::less<hknpNarrowPhaseTask::ExistingPairsSubTask> >   hksort.inl:143
namespace f4m_1418fb350 {
// src: PC_PDB_2019 0x1418fb350
// hkAlgorithm::quickSort<hknpNarrowPhaseTask::ExistingPairsSubTask, hkAlgorithm::less<hknpNarrowPhaseTask::ExistingPairsSubTask>>
// Sorts the array with the given comparison.

namespace hkAlgorithm
{

template <class T>
class less
{
};

template <class T, class LESS>
void quickSortRecursive(T* pArr, int iLeft, int iRight, LESS cmpLess);

template <class T, class LESS>
void quickSort(T* pArr, int iSize, LESS cmpLess)
{
	if (iSize > 1)
	{
		quickSortRecursive(pArr, 0, iSize - 1, cmpLess);
	}
}

}   // namespace hkAlgorithm

class hknpNarrowPhaseTask
{
public:
	struct ExistingPairsSubTask
	{
	};
};

template void hkAlgorithm::quickSort<hknpNarrowPhaseTask::ExistingPairsSubTask, hkAlgorithm::less<hknpNarrowPhaseTask::ExistingPairsSubTask>>(hknpNarrowPhaseTask::ExistingPairsSubTask* pArr, int iSize, hkAlgorithm::less<hknpNarrowPhaseTask::ExistingPairsSubTask> cmpLess);
}   // namespace f4m_1418fb350

// @f4 0x1418fb7d0
// hkArrayBase<hknpNarrowPhaseTask::ThreadOutput>::_reserve   hkarray.inl:76
namespace f4m_1418fb7e0 {
struct HashSlot_1418f6390;
struct HashTable_1418f6390;

struct HashSlot_1418fb7e0
{
    uint32_t value;
};

struct HashTable_1418fb7e0
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void hkArrayUtil_reserve(HashSlot_1418f6390*,void*,HashTable_1418f6390*,int,int);

HashSlot_1418fb7e0* hkArrayBase_reserve_2(HashTable_1418fb7e0* table, HashSlot_1418fb7e0* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve((HashSlot_1418f6390*)slot, key, (HashTable_1418f6390*)table, capacity, 0x710);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_1418fb7e0
