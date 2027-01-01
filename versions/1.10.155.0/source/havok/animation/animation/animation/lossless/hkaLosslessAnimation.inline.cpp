// The inline functions and templates of headers that the original's compiler wrote out for hkaLosslessAnimation.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include <xmmintrin.h>
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/math/quaternion/hkquaternionf.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/array/hkarray.h"

__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
__m128 (*phkMath_quadFabs)(const __m128 &) = &hkMath::quadFabs;
__m128 (*phkMath_quadFloor)(const __m128 &) = &hkMath::quadFloor;
template void hkArrayUtil::constructWithCopy<hkQuaternionf>(hkQuaternionf *, int, hkQuaternionf const &, hkTrait::TraitBool<1>);
template hkQuaternionf const & hkArrayBase<hkQuaternionf>::operator[](int) const;
template void hkArrayBase<hkQuaternionf>::_pushBack(hkMemoryAllocator &, hkQuaternionf const &);
template int hkArrayBase<hkQuaternionf>::getSize() const;
template void hkArray<hkQuaternionf, hkContainerHeapAllocator>::pushBack(hkQuaternionf const &);
