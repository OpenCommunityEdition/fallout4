// The inline functions and templates of headers that the original's compiler wrote out for hclUpdateSomeVertexFramesOperatorCpu.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hclBufferUtils;

#include <xmmintrin.h>
#include "havok/cloth/cloth/buffer/utils/hclbufferutils.h"
#include "havok/cloth/cloth/operator/updatevertexframes/hclupdatesomevertexframesoperator.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/source/common/base/container/array/hkarray.h"

__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
void (*phkMath_prefetch128)(const void *) = &hkMath::prefetch128;
unsigned int (*phkMath_min2_unsigned_int_unsigned_int)(unsigned int, unsigned int) = &hkMath::min2<unsigned int, unsigned int>;
int (*phkMath_max2_int_int)(int, int) = &hkMath::max2<int, int>;
template hkArray<hclUpdateSomeVertexFramesOperator::Triangle, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hclUpdateSomeVertexFramesOperator::Triangle>::hkArrayBase();
template hclUpdateSomeVertexFramesOperator::Triangle const & hkArrayBase<hclUpdateSomeVertexFramesOperator::Triangle>::operator[](int) const;
template hclUpdateSomeVertexFramesOperator::Triangle const * hkArrayBase<hclUpdateSomeVertexFramesOperator::Triangle>::begin() const;
template int hkArrayBase<hclUpdateSomeVertexFramesOperator::Triangle>::getSize() const;
