// The inline functions and templates of headers that the original's compiler wrote out for hkpGskManifoldUtil.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
#include <xmmintrin.h>
#include "havok/common/base/math/vector/hkintvector.h"
#include "havok/common/base/math/vector/hkvector4fcomparison.h"
#include "havok/source/geometry/internal/types/hkcdvertex.h"
#endif

#ifdef BETAVERSION
__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
template unsigned int hkVector4fComparison::anyIsSet<3>() const;
template hkIntVector const & hkIntVector::getConstant<2>();
template hkcdVertex const * hkAddByteOffsetConst<hkcdVertex>(hkcdVertex const *, __int64);
#endif
