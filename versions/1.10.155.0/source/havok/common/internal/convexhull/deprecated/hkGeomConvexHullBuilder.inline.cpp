// The inline functions and templates of headers that the original's compiler wrote out for hkGeomConvexHullBuilder.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include <xmmintrin.h>
#include "havok/common/base/algorithm/sort/hksort.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/math/vector/hkvector4fcomparison.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/array/hkarray.h"

__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
__m128 (*phkMath_quadFabs)(const __m128 &) = &hkMath::quadFabs;
float (*phkMath_fabs)(const float) = &hkMath::fabs;
template unsigned int hkVector4fComparison::allAreSet<3>() const;



















template void hkAlgorithm::quickSort<hkVector4f, hkBool (*)(hkVector4f &, hkVector4f &)>(hkVector4f *, int, hkBool (*)(hkVector4f &, hkVector4f &));

















template hkInplaceArray<int, 3, hkContainerHeapAllocator>::hkInplaceArray(int);








template hkInplaceArrayAligned16<hkVector4f, 64, hkContainerHeapAllocator>::hkInplaceArrayAligned16(int);










template hkInplaceArray<int, 3, hkContainerHeapAllocator>::~hkInplaceArray();








template hkInplaceArrayAligned16<hkVector4f, 64, hkContainerHeapAllocator>::~hkInplaceArrayAligned16();



























































template void hkArrayBase<int>::setSizeUnchecked(int);
