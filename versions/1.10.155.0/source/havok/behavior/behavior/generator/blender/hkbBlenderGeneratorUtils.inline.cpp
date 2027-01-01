// The inline functions and templates of headers that the original's compiler wrote out for hkbBlenderGeneratorUtils.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include <xmmintrin.h>
#include "havok/behavior/behavior/generator/blender/hkbblendergenerator.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/array/hkarray.h"

#ifdef BETAVERSION
__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
#endif
#ifdef BETAVERSION
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
#endif
#ifdef BETAVERSION
__m128 (*phkMath_quadFabs)(const __m128 &) = &hkMath::quadFabs;
#endif
template hkbBlenderGenerator::ChildInternalState const & hkArrayBase<hkbBlenderGenerator::ChildInternalState>::operator[](int) const;
