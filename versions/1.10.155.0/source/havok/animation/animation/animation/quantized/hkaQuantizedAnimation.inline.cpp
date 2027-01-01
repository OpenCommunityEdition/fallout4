// The inline functions and templates of headers that the original's compiler wrote out for hkaQuantizedAnimation.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include <xmmintrin.h>
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/math/qstransform/hkqstransformf.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/source/animation/animation/animation/hkaanimation.h"
#include "havok/source/animation/animation/animation/quantized/hkaquantizedanimation.h"
#include "havok/source/common/base/container/array/hkarray.h"

__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
template float * hkVector4f::getComponentAddress<0>();
template void hkaAnimation::DataChunk::setArray<unsigned char>(unsigned char const *, unsigned int);
template void hkaAnimation::DataChunk::setObject<hkaQuantizedAnimation>(hkaQuantizedAnimation const *);
template hkArray<hkQsTransformf, hkContainerTempAllocator>::hkArray(int);
template hkArray<hkQsTransformf, hkContainerTempAllocator>::~hkArray();
template void hkArray<hkQsTransformf, hkContainerTempAllocator>::clearAndDeallocate();
