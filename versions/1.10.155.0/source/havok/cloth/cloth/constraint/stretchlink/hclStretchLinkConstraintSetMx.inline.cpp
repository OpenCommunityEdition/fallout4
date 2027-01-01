// The inline functions and templates of headers that the original's compiler wrote out for hclStretchLinkConstraintSetMx.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/cloth/cloth/constraint/stretchlink/hclstretchlinkconstraintsetmx.h"
#include "havok/source/common/base/container/array/hkarray.h"
#ifdef BETAVERSION
#include <xmmintrin.h>
#endif

template hclStretchLinkConstraintSetMx::Single const * hkArrayBase<hclStretchLinkConstraintSetMx::Single>::begin() const;
template int hkArrayBase<hclStretchLinkConstraintSetMx::Single>::getSize() const;

#ifdef BETAVERSION
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
void (*phkMath_prefetch128)(const void *) = &hkMath::prefetch128;
#endif
