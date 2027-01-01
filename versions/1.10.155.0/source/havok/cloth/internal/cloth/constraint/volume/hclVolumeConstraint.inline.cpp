// The inline functions and templates of headers that the original's compiler wrote out for hclVolumeConstraint.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include <xmmintrin.h>
#include "havok/cloth/cloth/constraint/volume/hclvolumeconstraint.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/source/common/base/container/array/hkarray.h"

__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
__m128 (*phkMath_quadFabs)(const __m128 &) = &hkMath::quadFabs;
template hclVolumeConstraint::FrameData const * hkArrayBase<hclVolumeConstraint::FrameData>::begin() const;
