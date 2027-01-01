// The inline functions and templates of headers that the original's compiler wrote out for hkaPartitionedAnimationUtility.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/common/base/algorithm/sort/hksort.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/localarray/hklocalarray.h"
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/localarray/hklocalarray.h"

unsigned int (*phkMath_intInRange)(int, int, int) = &hkMath::intInRange;
template void hkArrayUtil::construct<hkStringPtr>(hkStringPtr *, int, hkTrait::TraitBool<0>);
template hkStringPtr * hkAllocateStack<hkStringPtr>(int, char const *);
template void hkDeallocateStack<hkStringPtr>(hkStringPtr *, int);
template void hkAlgorithm::insertionSort<short>(short *, int);
template void hkAlgorithm::insertionSort<short, hkAlgorithm::less<short>>(short *, int, hkAlgorithm::less<short>);
template hkLocalArray<hkStringPtr>::hkLocalArray(int);
template hkLocalArray<hkStringPtr>::~hkLocalArray();
template unsigned int hkAlgorithm::less<short>::operator()(short const &, short const &);
template void hkArrayBase<hkStringPtr>::_setSize(hkMemoryAllocator &, int);
template void hkArray<hkStringPtr, hkContainerHeapAllocator>::setSize(int);
template hkBool hkLocalArray<hkStringPtr>::wasReallocated() const;
