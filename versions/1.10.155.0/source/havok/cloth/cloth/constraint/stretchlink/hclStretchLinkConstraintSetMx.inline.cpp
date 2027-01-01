// The inline functions and templates of headers that the original's compiler wrote out for hclStretchLinkConstraintSetMx.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include <xmmintrin.h>
#include "havok/cloth/cloth/constraint/stretchlink/hclstretchlinkconstraintsetmx.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/source/common/base/container/array/hkarray.h"

__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
void (*phkMath_prefetch128)(const void *) = &hkMath::prefetch128;
template hclStretchLinkConstraintSetMx::Single const * hkArrayBase<hclStretchLinkConstraintSetMx::Single>::begin() const;
template int hkArrayBase<hclStretchLinkConstraintSetMx::Single>::getSize() const;
