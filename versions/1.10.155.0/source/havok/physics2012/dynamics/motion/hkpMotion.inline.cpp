// The inline functions and templates of headers that the original's compiler wrote out for hkpMotion.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
#include <xmmintrin.h>
#include "havok/common/base/math/swepttransform/hkswepttransformf.h"
#include "havok/common/base/types/physics/motionstate/hkmotionstate.h"
#endif

#ifdef BETAVERSION
__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
#endif
