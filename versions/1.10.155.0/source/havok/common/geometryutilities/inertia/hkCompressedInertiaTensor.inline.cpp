// The inline functions and templates of headers that the original's compiler wrote out for hkCompressedInertiaTensor.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkIntVector;

#include "havok/common/base/math/vector/hkintvector.h"
#ifdef BETAVERSION
#include <xmmintrin.h>
#endif

template void hkIntVector::setBroadcast<3>(hkIntVector const &);

#ifdef BETAVERSION
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
#endif
