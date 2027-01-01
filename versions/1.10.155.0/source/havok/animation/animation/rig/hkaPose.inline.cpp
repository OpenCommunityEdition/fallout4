// The inline functions and templates of headers that the original's compiler wrote out for hkaPose.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkaPose;

#include <xmmintrin.h>
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/math/qstransform/hkqstransformf.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/animation/animation/rig/hkapose.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"

__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
template hkResult hkArrayBase<float>::_reserveExactly(hkMemoryAllocator &, int);
template void hkArrayBase<hkQsTransformf>::_setData(hkQsTransformf *, int, int, hkTrait::TraitBool<1>);
template void hkArrayBase<hkQsTransformf>::_setDataUnchecked(hkQsTransformf *, int, int);
template hkResult hkArray<float, hkContainerHeapAllocator>::reserveExactly(int);
template void hkArrayBase<hkQsTransformf>::setDataUserFree(hkQsTransformf *, int, int);
template void hkArray<float, hkContainerHeapAllocator>::setSize(int, float const &);

template void hkArrayUtil::constructWithCopy<float>(float *, int, float const &, hkTrait::TraitBool<1>);
template void hkArrayBase<float>::_setSize(hkMemoryAllocator &, int, float const &);
