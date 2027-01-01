// The inline functions and templates of headers that the original's compiler wrote out for hkaQuantizedAnimation.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/qstransform/hkqstransformf.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/source/common/base/container/array/hkarray.h"
#ifdef BETAVERSION
#include <xmmintrin.h>
#endif

template float * hkVector4f::getComponentAddress<0>();
template hkArray<hkQsTransformf, hkContainerTempAllocator>::hkArray(int);
template hkArray<hkQsTransformf, hkContainerTempAllocator>::~hkArray();
template void hkArray<hkQsTransformf, hkContainerTempAllocator>::clearAndDeallocate();

#ifdef BETAVERSION
__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
#endif
