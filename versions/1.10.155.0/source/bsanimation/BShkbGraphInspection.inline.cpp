// The inline functions and templates of headers that the original's compiler wrote out for BShkbGraphInspection.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bsanimation/bshkbgraphinspection.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/behavior/behavior/variables/hkbvariableinfo.h"
#include "havok/source/common/base/container/array/hkarray.h"

template BSScrapArray<BShkbUtils::StateRecursionData>::BSScrapArray(unsigned int);
template BSTArray<BShkbUtils::StateRecursionData, BSScrapArrayAllocator>::BSTArray(unsigned int);
template BSTArray<BShkbUtils::StateRecursionData, BSScrapArrayAllocator>::~BSTArray<BShkbUtils::StateRecursionData, BSScrapArrayAllocator>();
template BShkbUtils::StateRecursionData & BSTArray<BShkbUtils::StateRecursionData, BSScrapArrayAllocator>::operator[](unsigned int);
template void BSTArray<BShkbUtils::StateRecursionData, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<BShkbUtils::StateRecursionData, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template bool BSTArray<BShkbUtils::StateRecursionData, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template unsigned int BSTArray<BShkbUtils::StateRecursionData, BSScrapArrayAllocator>::QAllocSize() const;
template int const * hkArrayBase<int>::begin() const;
template int hkArrayBase<hkbVariableInfo>::getSize() const;
template hkBool hkArrayBase<hkbVariableInfo>::isEmpty() const;
template hkResult hkArray<int, hkContainerHeapAllocator>::reserve(int);
