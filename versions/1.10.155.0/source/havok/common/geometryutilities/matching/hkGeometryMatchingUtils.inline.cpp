// The inline functions and templates of headers that the original's compiler wrote out for hkGeometryMatchingUtils.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include <xmmintrin.h>
#include "havok/common/base/algorithm/collide/1axissweep/hk1axissweep.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/array/hkarray.h"

__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
int (*phkMath_max2_int_int)(int, int) = &hkMath::max2<int, int>;


template void hkArrayUtil::destruct<hkKeyPair>(hkKeyPair *, int, hkTrait::TraitBool<0>);
template int const * hkAddByteOffsetConst<int>(int const *, __int64);

template hkArray<hkKeyPair, hkContainerTempAllocator>::hkArray();

template hkArrayBase<hkKeyPair>::hkArrayBase();

template hkArray<hkKeyPair, hkContainerTempAllocator>::~hkArray();
template hkArrayBase<hkKeyPair>::~hkArrayBase();

template hkKeyPair & hkArrayBase<hkKeyPair>::operator[](int);
template void hkArrayBase<hkKeyPair>::_clearAndDeallocate(hkMemoryAllocator &);


template hkResult hkArrayBase<hkKeyPair>::_reserve(hkMemoryAllocator &, int);


template void hkArrayBase<hkKeyPair>::_setSize(hkMemoryAllocator &, int);
template hkKeyPair * hkArrayBase<hkKeyPair>::begin();
template void hkArrayBase<hkKeyPair>::clear();

template void hkArray<hkKeyPair, hkContainerTempAllocator>::clearAndDeallocate();

template void hkArray<hkKeyPair, hkContainerTempAllocator>::setSize(int);
