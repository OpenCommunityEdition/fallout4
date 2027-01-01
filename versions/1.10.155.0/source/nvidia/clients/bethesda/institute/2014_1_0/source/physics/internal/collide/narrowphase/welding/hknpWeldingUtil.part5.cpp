#include "f4_common.h"
#include <emmintrin.h>

// @f4 0x141901840
// hkAlgorithm::quickSort<hknpWeldingUtil::ManifoldData,hkAlgorithm::less<hknpWeldingUtil::ManifoldData> >   hksort.inl:143
namespace f4m_141901850 {
// src: PC_PDB_2019 0x141901850
// hkAlgorithm::quickSort<hknpWeldingUtil::ManifoldData, hkAlgorithm::less<hknpWeldingUtil::ManifoldData>>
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

class hknpWeldingUtil
{
public:
	struct ManifoldData
	{
	};
};

template void hkAlgorithm::quickSort<hknpWeldingUtil::ManifoldData, hkAlgorithm::less<hknpWeldingUtil::ManifoldData>>(hknpWeldingUtil::ManifoldData* pArr, int iSize, hkAlgorithm::less<hknpWeldingUtil::ManifoldData> cmpLess);
}   // namespace f4m_141901850
