// The inline functions and templates of headers that the original's compiler wrote out for hkpConvexListShape.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkpConvexListShape;

#include <xmmintrin.h>
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/math/vector/hkintvector.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/array/hkarray.h"

__m128 (*phkMath_quadFabs)(const __m128 &) = &hkMath::quadFabs;


template void hkIntVector::setShiftLeft32<8>(hkIntVector const &);















